-- ===========================================================
-- Title		:	usp_JoinCraftUnion
-- Author		:	ÃßÀ±½Ä / Choo YoonShik (soulmate@ncsoft.com)
-- Create date	:	2016-11-18
-- Description	:	
-- ===========================================================
CREATE PROCEDURE dbo.usp_JoinCraftUnion
(
	@PCID					BIGINT,
	@UnionType				TINYINT,
	@Quota					TINYINT
)
AS
BEGIN
	SET NOCOUNT, XACT_ABORT ON;
	
	DECLARE	@INIT_TRANCOUNT							INT	= @@TRANCOUNT,
			-- Error Code
			@ERR_SUCCESS							INT = 0,
			@ERR_FAILURE							INT = 1,
			@ERR_EXCEEDED_REGISTRATION_QUOTA		INT = 2,
			@ERR_ALREADY_REGISTERED					INT = 3;
	
	BEGIN TRY
	
		
		-- Transaction validity check
		IF	(@@NESTLEVEL = 1 AND @INIT_TRANCOUNT > 0)
			RAISERROR(N'invalid initial transaction, init trancount:%d', 16, @ERR_FAILURE, @INIT_TRANCOUNT);
		
		-- Parameter validity check
		IF	(	ISNULL(@PCID, -1) <= 0
				OR	ISNULL(@UnionType, -1) <= 0	)
			RAISERROR(N'invalid parameter, pcId:0x%I64X, unionType:%d', 16, @ERR_FAILURE,
											@PCID, @UnionType);
												
		IF (@Quota <= (SELECT COUNT(*) FROM dbo.CraftUnion WHERE PCID = @PCID))
			RAISERROR(N'exceeded registration quota, pcId:0x%I64X, unionType:%d, quota:%d', 16, @ERR_EXCEEDED_REGISTRATION_QUOTA,
											@PCID, @UnionType, @Quota);

		IF  EXISTS ( SELECT 1 FROM dbo.CraftUnion WHERE PCID = @PCID AND UnionType = @UnionType)
			RAISERROR(N'joined already, pcId:0x%I64X, unionType:%d', 16, @ERR_ALREADY_REGISTERED,
											@PCID, @UnionType);
											
		IF	(@INIT_TRANCOUNT = 0)
			BEGIN TRAN
		
		INSERT INTO dbo.CraftUnion 
			(PCID, UnionType, UnionExp)
		VALUES 
			(@PCID, @UnionType, 0);
		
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


