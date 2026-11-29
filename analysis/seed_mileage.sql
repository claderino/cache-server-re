SET NOCOUNT ON;
INSERT INTO dbo.MileageDeposit
 (MileageDepositID,PCID,WorldID,GameAccontID,MileagePlanID,MileageExpirationTime,
  BaseMileage,BonusMileage,DepositState,DepositStateModificationTime,DepositErrorNo,RegistrationTime)
VALUES
 (777,171,7801,NEWID(),12,GETDATE(),100,20,2,GETDATE(),NULL,GETDATE());
SELECT COUNT(*) FROM dbo.MileageDeposit;
