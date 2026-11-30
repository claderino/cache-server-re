-- ===========================================================
-- Title		:	usp_RollBackToRegisterCraft
-- Author		:	ÃßÀ±½Ä / Choo YoonShik (soulmate@ncsoft.com)
-- Create date	:	2016-11-18
-- Description	:	
-- ===========================================================
CREATE PROCEDURE dbo.usp_RollBackToRegisterCraft
(
	@PCID				BIGINT,
	@TransactionType	INT
)
AS
BEGIN
	SET NOCOUNT, XACT_ABORT ON;
	
	DECLARE	@INIT_TRANCOUNT		INT	= @@TRANCOUNT,
			-- Error Code
			@ERR_SUCCESS		INT = 0,
			@ERR_FAILURE		INT = 1;
	
	BEGIN TRY
		-- Transaction validity check
		IF	(@@NESTLEVEL = 1 AND @INIT_TRANCOUNT > 0)
			RAISERROR(N'invalid initial transaction, init trancount:%d', 16, @ERR_FAILURE, @INIT_TRANCOUNT);
		
		-- Parameter validity check
		IF	(	ISNULL(@PCID, -1) <= 0
				OR	ISNULL(@TransactionType, -1) <= 0	)
			RAISERROR(N'invalid parameter, pcId:0x%I64X, transactionType:%d', 16, @ERR_FAILURE, @PCID, @TransactionType);
		
		IF	(@INIT_TRANCOUNT = 0)
			BEGIN TRAN
		
		BEGIN
			DECLARE	@ret	INT		= @ERR_FAILURE;
			DECLARE @CraftID BIGINT = 0
		
			
			DECLARE @Transaction TABLE 
			(
				ROWID			TINYINT IDENTITY(1,1),
				TransactionID	BIGINT
			)
			
			INSERT	INTO @Transaction
			SELECT	TransactionID
			FROM	dbo.PropertyTransactionLog
			WITH	(UPDLOCK, FORCESEEK)
			WHERE	PCID			= @PCID
			AND		TransactionType	= @TransactionType
			GROUP BY TransactionID
			
			DECLARE @IDX TINYINT = 1
			DECLARE @TX_COUNT TINYINT = (SELECT COUNT(*) FROM @Transaction)
			
			WHILE (@IDX <= @TX_COUNT)
			BEGIN	
				SELECT	@CraftID = TransactionID
				FROM	@Transaction
				WHERE	ROWID = @IDX
			
				EXEC	@ret	= dbo.usp_UndoPropertyTransaction	@PCID, @TransactionType, @CraftID;
				IF	(@ret != @ERR_SUCCESS)
					RAISERROR(N'failed to undo property transaction, pcId:0x%I64X, transactionType:%d, craftId:0x%I64X', 16, @ERR_FAILURE, @PCID, @TransactionType, @CraftID);
				
				EXEC	@ret	= dbo.usp_CancelToRegisterCraft	@PCID, @TransactionType, @CraftID;
				IF	(@ret != @ERR_SUCCESS)
					RAISERROR(N'failed to cancel to register craft, pcId:0x%I64X, transactionType:%d, craftId:0x%I64X', 16, @ERR_FAILURE, @PCID, @TransactionType, @CraftID);			
			
				SET @IDX = @IDX + 1
			END
		END
		
		IF	(@INIT_TRANCOUNT = 0)
			COMMIT;
		
		RETURN	@ERR_SUCCESS;
	END TRY
	BEGIN CATCH
		IF	(XACT_STATE() != 0 AND @INIT_TRANCOUNT = 0)	BEGIN
			ROLLBACK;
			EXEC dbo.usp_LogError;
		END
		
		DECLARE	@ERR_NUMBER		INT				= ERROR_NUMBER(),
				@ERR_SEVERITY	INT				= ERROR_SEVERITY(),
				@ERR_STATE		INT				= ERROR_STATE(),
				@ERR_PROCEDURE	NVARCHAR(126)	= ERROR_PROCEDURE(),
				@ERR_MESSAGE	NVARCHAR(2048)	= ERROR_MESSAGE(),
				@ERR_CODE		INT				= @ERR_FAILURE;
		
		IF	(@ERR_NUMBER >= 50000)	BEGIN
			IF	(@ERR_PROCEDURE = OBJECT_NAME(@@PROCID))
				SET	@ERR_CODE = @ERR_STATE;
		END
		
		IF	(@@NESTLEVEL = 1)
			RAISERROR(N'[%s], %s', @ERR_SEVERITY, @ERR_CODE, @ERR_PROCEDURE, @ERR_MESSAGE);
		ELSE
			RAISERROR(@ERR_MESSAGE, @ERR_SEVERITY, @ERR_CODE);
		
		RETURN	@ERR_CODE;
	END CATCH
END


