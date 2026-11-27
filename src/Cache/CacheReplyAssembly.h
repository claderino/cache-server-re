#pragma once
#include <vector>
namespace cached {
// Assemble the full reassembled cmd 25 logical stream from live DB data.
// `templatePath` supplies the protocol framing for sections whose DB field map
// is not yet transcribed (trailing child sections and tail).
bool ComposeLoadCharacterReply(long long pcId, long long gameTid, long long guildId,
                               const wchar_t* templatePath,
                               std::vector<unsigned char>& out);
// Rebuild the 5 chained wire frames using the template's framing.
bool FragmentReply(const std::vector<unsigned char>& logical,
                   const wchar_t* templatePath,
                   std::vector<std::vector<unsigned char> >& frames);
}
