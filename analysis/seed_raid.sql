SET NOCOUNT ON;
SET IDENTITY_INSERT dbo.RaidDungeon ON;
INSERT INTO dbo.RaidDungeon (RaidDungeonID,RaidDungeonDataID,ProgressStep,ExpirationTime,RegistrationTime)
VALUES (777,6,1,123,GETDATE());
SET IDENTITY_INSERT dbo.RaidDungeon OFF;
SELECT RaidDungeonID,RaidDungeonDataID,ProgressStep,ExpirationTime FROM dbo.RaidDungeon WHERE RaidDungeonID=777;
