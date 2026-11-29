SET NOCOUNT ON;
INSERT INTO dbo.PropertyTransactionLog
 (PCID,TransactionType,TransactionID,OperationIndex,Done,PropertyType,PropertyKey,SyncType,OperationLog,InstanceLog,RegistrationTime,LastUpdateTime)
VALUES
 (6,1,777,3,0,2,12345,N'A',NULL,NULL,GETDATE(),GETDATE());
SELECT COUNT(*) AS n FROM dbo.PropertyTransactionLog;
