// Assembles the cmd 25 reply from DB-driven section composers.
#include "CacheReplyAssembly.h"
#include "CacheDB.h"
#include "CacheCharFieldMaps.h"

#include <stdio.h>
#include <string.h>
#include <vector>

namespace cached {
namespace {

void Defragment(const std::vector<unsigned char>& frames, std::vector<unsigned char>& out) {
    out.clear();
    size_t off = 0;
    while (off + 8 <= frames.size()) {
        unsigned short len = (unsigned short)(frames[off] | (frames[off + 1] << 8));
        if (len < 8 || off + len > frames.size()) break;
        out.insert(out.end(), frames.begin() + off + 8, frames.begin() + off + len);
        off += len;
    }
}

struct Section { const CharFieldMap* map; size_t start; };
static const Section kSections[] = {
    {&kMap_Weapon, 540}, {&kMap_CostumeA, 1733}, {&kMap_CostumeB, 2029},
    {&kMap_Grocery, 3364}, {&kMap_Grocery2, 7264}, {&kMap_Gem, 7345},
    {&kMap_Quest, 8496}, {&kMap_AccessoryA, 12989}, {&kMap_AccessoryB, 14987},
    {&kMap_Skill1, 16579}, {&kMap_Skill2, 17115},
};

} // namespace

bool ComposeLoadCharacterReply(long long pcId, long long gameTid, long long guildId,
                               const wchar_t* templatePath,
                               std::vector<unsigned char>& out) {
    FILE* f = _wfopen(templatePath, L"rb");
    if (!f) return false;
    std::vector<unsigned char> frames;
    unsigned char buf[65536];
    size_t n;
    while ((n = fread(buf, 1, sizeof(buf), f)) > 0) frames.insert(frames.end(), buf, buf + n);
    fclose(f);
    Defragment(frames, out);
    if (out.empty()) return false;
    std::vector<unsigned char> original = out;  // pristine template for known gaps

    std::vector<unsigned char> base;
    if (!CacheDB_ComposeCharacterBase(pcId, gameTid, guildId, base)) return false;
    if (base.size() > out.size()) return false;
    memcpy(out.data(), base.data(), base.size());

    for (size_t i = 0; i < sizeof(kSections) / sizeof(kSections[0]); ++i) {
        std::vector<unsigned char> sec;
        if (!CacheDB_ComposeChildSection(pcId, *kSections[i].map, sec)) return false;
        size_t at = kSections[i].start;
        if (at + sec.size() > out.size()) return false;
        memcpy(out.data() + at, sec.data(), sec.size());
    }
    // DB-driven varbinary blobs in the trailing span.
    struct BlobPatch { const char* table; const char* column; size_t offset; };
    static const BlobPatch kBlobs[] = {
        {"QuestList", "flags", 11579},
        {"QuestList", "times", 11799},
        {"ActivatedTeleport", "flags", 11854},
        {"ClientOption", "optionData", 11889},
    };
    for (size_t i = 0; i < sizeof(kBlobs) / sizeof(kBlobs[0]); ++i) {
        std::vector<unsigned char> blob;
        if (CacheDB_LoadBlob(pcId, kBlobs[i].table, kBlobs[i].column, blob) &&
            kBlobs[i].offset + blob.size() <= out.size())
            memcpy(out.data() + kBlobs[i].offset, blob.data(), blob.size());
    }

    // RecycleTimeProperty: two u64 timestamps at 11534 (groupid 2) and 11554 (groupid 10).
    struct RecyclePatch { int group; size_t offset; };
    static const RecyclePatch kRecycle[] = {{2, 11534}, {10, 11554}};
    for (size_t i = 0; i < sizeof(kRecycle) / sizeof(kRecycle[0]); ++i) {
        long long t = 0;
        if (!CacheDB_LoadIntByGroup(pcId, "RecycleTimeProperty", "time",
                                    kRecycle[i].group, t)) continue;
        for (int b = 0; b < 8 && kRecycle[i].offset + b < out.size(); ++b)
            out[kRecycle[i].offset + b] = (unsigned char)((unsigned long long)t >> (8 * b));
    }

    // ContentQuotaProperty values located by DB-value search in the wire.
    struct QuotaPatch { const char* column; size_t offset; };
    static const QuotaPatch kQuota[] = {
        {"quantity", 16565}, {"last_update_time", 16575}};
    for (size_t i = 0; i < sizeof(kQuota) / sizeof(kQuota[0]); ++i) {
        long long v = 0;
        if (!CacheDB_LoadInt(pcId, "ContentQuotaProperty", kQuota[i].column, v)) continue;
        for (int b = 0; b < 8 && kQuota[i].offset + b < out.size(); ++b)
            out[kQuota[i].offset + b] = (unsigned char)((unsigned long long)v >> (8 * b));
    }

    // ExtraCreatureProperty.vitality1 and RandomStore slot numbers
    // (located by broad controlled mutation: original-vs-ours 3 diffs).
    {
        long long v = 0;
        if (CacheDB_LoadInt(pcId, "ExtraCreatureProperty", "vitality1", v) &&
            16488 < out.size())
            out[16488] = (unsigned char)v;
        long long r0 = 0, r1 = 0;
        if (CacheDB_LoadIntPair(pcId, "RandomStore", "random_store_number", r0, r1)) {
            if (17955 < out.size()) out[17955] = (unsigned char)r0;
            if (18270 < out.size()) out[18270] = (unsigned char)r1;
        }
    }

    // SkillPage fields (mapped by controlled mutation against the original).
    struct IntPatch { const char* column; size_t offset; int width; };
    static const IntPatch kSkillFields[] = {
        {"skill_version", 17887, 4},
        {"skill_page_enable1", 17896, 1},
        {"skill_page_attribute1", 17931, 1}, {"skill_page_attribute2", 17934, 1},
        {"skill_page_attribute3", 17937, 1}, {"skill_page_attribute4", 17940, 1},
        {"skill_page_attribute5", 17943, 1},
        {"skill_statpoint_attacker", 17946, 1},
        {"skill_statpoint_defender", 17950, 1},
    };
    for (size_t i = 0; i < sizeof(kSkillFields) / sizeof(kSkillFields[0]); ++i) {
        long long v = 0;
        if (!CacheDB_LoadInt(pcId, "SkillPage", kSkillFields[i].column, v)) continue;
        size_t off = kSkillFields[i].offset;
        if (off + kSkillFields[i].width > out.size()) continue;
        for (int b = 0; b < kSkillFields[i].width; ++b)
            out[off + b] = (unsigned char)((unsigned long long)v >> (8 * b));
    }

    // Known field-map gap: five QuestProperty mission flags at these offsets.
    // Preserve the template bytes until the exact struct layout is mapped.
    static const size_t kQuestGapOffsets[] = {10241, 10248, 10251, 10255, 10258};
    for (size_t i = 0; i < sizeof(kQuestGapOffsets) / sizeof(kQuestGapOffsets[0]); ++i)
        out[kQuestGapOffsets[i]] = original[kQuestGapOffsets[i]];
    return true;
}

bool FragmentReply(const std::vector<unsigned char>& logical,
                   const wchar_t* templatePath,
                   std::vector<std::vector<unsigned char> >& frames) {
    frames.clear();
    FILE* f = _wfopen(templatePath, L"rb");
    if (!f) return false;
    std::vector<unsigned char> templateFrames;
    unsigned char b[65536];
    size_t got;
    while ((got = fread(b, 1, sizeof(b), f)) > 0)
        templateFrames.insert(templateFrames.end(), b, b + got);
    fclose(f);
    size_t toff = 0, loff = 0;
    while (toff + 8 <= templateFrames.size()) {
        unsigned short len = (unsigned short)(templateFrames[toff] | (templateFrames[toff + 1] << 8));
        if (len < 8 || toff + len > templateFrames.size()) return false;
        size_t payloadLen = len - 8;
        if (loff + payloadLen > logical.size()) return false;
        // keep cmd + chain word from the template header (bytes 2..7)
        std::vector<unsigned char> frame(templateFrames.begin() + toff + 2,
                                         templateFrames.begin() + toff + 8);
        frame.insert(frame.begin(), 0);
        frame.insert(frame.begin(), 0);  // reserved length word, filled below
        frame.insert(frame.end(), logical.begin() + loff, logical.begin() + loff + payloadLen);
        unsigned short newLen = (unsigned short)frame.size();
        frame[0] = (unsigned char)(newLen & 0xFF);
        frame[1] = (unsigned char)(newLen >> 8);
        frames.push_back(frame);
        toff += len;
        loff += payloadLen;
    }
    return loff == logical.size();
}

} // namespace cached
