// Assembles the cmd 25 reply from DB-driven section composers.
#include "CacheReplyAssembly.h"
#include "CacheDB.h"
#include "CacheCharFieldMaps.h"
#include "CacheResidualStream.h"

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
    (void)templatePath; // retained for API compatibility; bytes are embedded
    out.assign(kResidualStream, kResidualStream + sizeof(kResidualStream));
    std::vector<unsigned char> original = out;  // pristine constants for known gaps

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
    struct QuotaPatch { const char* column; size_t offset; int width; };
    static const QuotaPatch kQuota[] = {
        {"data_id", 16553, 1}, {"quantity", 16565, 8}, {"last_update_time", 16575, 8}};
    for (size_t i = 0; i < sizeof(kQuota) / sizeof(kQuota[0]); ++i) {
        long long v = 0;
        if (!CacheDB_LoadInt(pcId, "ContentQuotaProperty", kQuota[i].column, v)) continue;
        for (int b = 0; b < kQuota[i].width && kQuota[i].offset + b < out.size(); ++b)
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

    // RandomStore per-row fields (controlled mutation against the original).
    // Each row's block is 315 bytes apart; both seeded rows share the values.
    struct StorePatch { const char* column; size_t a; size_t b; };
    static const StorePatch kStoreFields[] = {
        {"schedule_number", 17967, 18282},
        {"slot_count", 17977, 18292},
        {"free_draw_count", 17980, 18295},
        {"premium_draw_count", 17983, 18298},
    };
    for (size_t i = 0; i < sizeof(kStoreFields) / sizeof(kStoreFields[0]); ++i) {
        long long v0 = 0, v1 = 0;
        if (!CacheDB_LoadIntPair(pcId, "RandomStore", kStoreFields[i].column, v0, v1)) continue;
        if (kStoreFields[i].a < out.size()) out[kStoreFields[i].a] = (unsigned char)v0;
        if (kStoreFields[i].b < out.size()) out[kStoreFields[i].b] = (unsigned char)v1;
    }
    // RandomStore timestamp (8-byte) and ExtraCreature vitality recharge time.
    {
        long long t0 = 0, t1 = 0;
        if (CacheDB_LoadIntPair(pcId, "RandomStore", "last_update_time", t0, t1)) {
            static const size_t kTs[2] = {17992, 18307};
            for (int r = 0; r < 2; ++r)
                for (int b = 0; b < 8 && kTs[r] + b < out.size(); ++b)
                    out[kTs[r] + b] = (unsigned char)((unsigned long long)(r ? t1 : t0) >> (8 * b));
        }
        long long vt = 0;
        if (CacheDB_LoadInt(pcId, "ExtraCreatureProperty", "vitality1_last_recharge_time", vt))
            for (int b = 0; b < 2 && 16494 + b < out.size(); ++b)
                out[16494 + b] = (unsigned char)((unsigned long long)vt >> (8 * b));
    }

    // Eight item slots per RandomStore row, 33 bytes apart; row stride 315.
    static const char* const kItemCols[6] = {
        "item_data_id_", "item_level_", "item_amount_", "item_price_money_",
        "item_price_item_data_id_", "item_price_item_amount_" };
    static const size_t kItemOffs[6] = {18008, 18014, 18017, 18021, 18031, 18037};
    static const size_t kItemWidths[6] = {2, 1, 2, 2, 2, 2};
    for (int slot = 1; slot <= 8; ++slot) {
        for (int f = 0; f < 6; ++f) {
            char col[32];
            sprintf_s(col, "%s%d", kItemCols[f], slot);
            long long v0 = 0, v1 = 0;
            if (!CacheDB_LoadIntPair(pcId, "RandomStore", col, v0, v1)) continue;
            size_t a = kItemOffs[f] + 33 * (size_t)(slot - 1);
            size_t b = a + 315;
            for (int byte = 0; byte < kItemWidths[f]; ++byte) {
                if (a + byte < out.size()) out[a + byte] = (unsigned char)(v0 >> (8 * byte));
                if (b + byte < out.size()) out[b + byte] = (unsigned char)(v1 >> (8 * byte));
            }
        }
    }

    // SkillPage fields (mapped by controlled mutation against the original).
    struct IntPatch { const char* column; size_t offset; int width; };
    static const IntPatch kSkillFields[] = {
        {"current_skill_page", 17893, 1},
        {"skill_version", 17887, 4},
        {"skill_page_enable1", 17896, 1}, {"skill_page_enable2", 17903, 1},
        {"skill_page_enable3", 17910, 1}, {"skill_page_enable4", 17917, 1},
        {"skill_page_enable5", 17924, 1},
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

    // Season combat / time-attack / duel-bot records (mapped by controlled mutation).
    {
        struct F { const char* col; size_t off; int width; };
        static const F kCombat[] = {
            {"Win", 18596, 1}, {"Draw", 18600, 1}, {"Lose", 18604, 1},
            {"Disconnect", 18608, 1}, {"WinningStreak", 18612, 1},
            {"LongestWinningStreak", 18616, 1},
            {"DefaultRatingScore", 18620, 4}, {"RatingScore", 18624, 4}};
        for (size_t i = 0; i < sizeof(kCombat) / sizeof(kCombat[0]); ++i) {
            long long v = 0;
            if (!CacheDB_LoadInt(pcId, "SeasonContentsCombatRecord", kCombat[i].col, v)) continue;
            for (int b = 0; b < kCombat[i].width && kCombat[i].off + b < out.size(); ++b)
                out[kCombat[i].off + b] = (unsigned char)((unsigned long long)v >> (8 * b));
        }
        struct TF { const char* col; size_t a; size_t b; int width; };
        static const TF kAttack[] = {
            {"BestGrade", 18633, 18708, 1}, {"BestGradeRemainTime", 18635, 18710, 4},
            {"LastGrade", 18639, 18714, 1}, {"LastGradeRemainTime", 18641, 18716, 4}};
        for (size_t i = 0; i < sizeof(kAttack) / sizeof(kAttack[0]); ++i) {
            long long both[2] = {0, 0};
            if (CacheDB_LoadIntMany(pcId, "SeasonContentsTimeAttackRecord",
                                    kAttack[i].col, both, 2) < 2) continue;
            long long v0 = both[0], v1 = both[1];
            for (int b = 0; b < kAttack[i].width; ++b) {
                if (kAttack[i].a + b < out.size())
                    out[kAttack[i].a + b] = (unsigned char)((unsigned long long)v0 >> (8 * b));
                if (kAttack[i].b + b < out.size())
                    out[kAttack[i].b + b] = (unsigned char)((unsigned long long)v1 >> (8 * b));
            }
        }
        long long versions[7] = {0};
        if (CacheDB_LoadIntMany(pcId, "DuelBotTrainingRoomScore",
                                "DuelBotTrainingRoomVersion", versions, 7) > 0)
            for (int i = 0; i < 7; ++i)
                for (int b = 0; b < 2 && 18810 + 24 * i + b < out.size(); ++b)
                    out[18810 + 24 * i + b] = (unsigned char)((unsigned long long)versions[i] >> (8 * b));
        // Ten grade pairs occupy the remaining 20 bytes of each 24-byte row.
        long long grades[20 * 7] = {0};
        if (CacheDB_LoadDuelBotGrades(pcId, grades) > 0)
            for (int f = 0; f < 20; ++f)
                for (int i = 0; i < 7; ++i) {
                    size_t at = 18810 + 24 * (size_t)i + 4 + (size_t)f;
                    if (at < out.size()) out[at] = (unsigned char)grades[f * 7 + i];
                }
    }

    // CraftUnion: two 3-byte records (u8 UnionType, u16 UnionExp), table order.
    {
        long long types[2] = {0}, exps[2] = {0};
        int nt = CacheDB_LoadIntMany(pcId, "CraftUnion", "UnionType", types, 2);
        int ne = CacheDB_LoadIntMany(pcId, "CraftUnion", "UnionExp", exps, 2);
        if (nt >= 2 && ne >= 2 && 18988 <= out.size()) {
            for (int r = 0; r < 2; ++r) {
                size_t at = 18982 + 3 * (size_t)r;
                out[at] = (unsigned char)types[r];
                out[at + 1] = (unsigned char)((unsigned long long)exps[r] & 0xff);
                out[at + 2] = (unsigned char)(((unsigned long long)exps[r] >> 8) & 0xff);
            }
        }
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
    (void)templatePath;
    frames.clear();
    // Verified fragmentation of the original: payload sizes of the 5 frames.
    static const size_t kPayloadSizes[] = {3956, 3970, 3949, 3933, 3182};
    static const unsigned int kChains[] = {18990, 0xFFFFFFFFu, 0xFFFFFFFFu,
                                           0xFFFFFFFFu, 0};
    size_t loff = 0;
    for (size_t i = 0; i < sizeof(kPayloadSizes) / sizeof(kPayloadSizes[0]); ++i) {
        size_t n = kPayloadSizes[i];
        if (loff + n > logical.size()) return false;
        std::vector<unsigned char> frame;
        frame.push_back(0); frame.push_back(0); // length word, filled below
        frame.push_back(0x1A); frame.push_back(0x00); // command
        unsigned int chain = kChains[i];
        for (int b = 0; b < 4; ++b) frame.push_back((unsigned char)(chain >> (8 * b)));
        frame.insert(frame.end(), logical.begin() + loff, logical.begin() + loff + n);
        unsigned short newLen = (unsigned short)frame.size();
        frame[0] = (unsigned char)(newLen & 0xFF);
        frame[1] = (unsigned char)(newLen >> 8);
        frames.push_back(frame);
        loff += n;
    }
    return loff == logical.size();
}

} // namespace cached
