SET NOCOUNT ON;
SET IDENTITY_INSERT dbo.Craft ON;
INSERT INTO dbo.Craft
 (CraftID,RecipeID,PCID,UnionType,StartTime,EndTime,CraftState,RegistrationTime,LastUpdateTime,RewardExp,
  ItemDataID_1,ItemLevel_1,ItemAmount_1)
VALUES
 (777,10,6,1,GETDATE(),DATEADD(day,1,GETDATE()),2,GETDATE(),GETDATE(),100,823410,1,5);
SET IDENTITY_INSERT dbo.Craft OFF;
SELECT CraftID,PCID,CraftState FROM dbo.Craft WHERE CraftID=777;
