-- Deterministic test rows for the oracle batch, applied after restoring
-- analysis/db/BlGame01.bak into BlGame01_RE.
SET QUOTED_IDENTIFIER ON;
SET IDENTITY_INSERT dbo.SeasonContentsRankingLog ON;
INSERT INTO dbo.SeasonContentsRankingLog
 (SeasonContentsRankingLogID, SeasonContentsType, SeasonContentsScheduleNumber,
  PlayerID, PlayerName, DefaultPrimaryScore, PrimaryScore, SecondaryScore,
  WorldID, Job, GuildID, GuildName, LogSummary, RegistrationTime, PlayerType)
VALUES
 (2195786293319827806, 1, 770, 3, N'', 100, 200, 3, 7801, 6, 6,
  N'TestGuild', N'summary', '2024-01-02 03:04:05', 2);
SET IDENTITY_INSERT dbo.SeasonContentsRankingLog OFF;
