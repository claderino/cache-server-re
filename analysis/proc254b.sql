-- ===========================================================
-- Title		:	usp_InsertRaidDungeon
-- Author		:	Youngsu Cho(zerosu@ncsoft.com)
-- Create date	:	2015-04-13
-- Description	:	
-- ===========================================================
CREATE PROCEDURE dbo.usp_InsertRaidDungeon
(
	@RaidDungeonDataID	INT,
	@ProgressStep		TINYINT,
	@ExpirationTime		BIGINT,
	@RaidDungeonID		BIGINT		OUTPUT
)
AS
BEGIN
	SET NOCOUNT, XACT_ABORT ON;
	
	SET @RaidDungeonID	= 0;
	
	DECLARE	@INIT_TRANCOUNT		INT	= @@TRANCOUNT,
			-- Error Code
			@ERR_SUCCESS		INT	= 0,
			@ERR_FAILURE		INT	= 1;
	
	BEGIN TRY
		-- Transaction validity check
		IF	(@@NESTLEVEL = 1 AND @INIT_TRANCOUNT > 0)
			RAISERROR(N'invalid initial transaction, init trancount:%d', 16, @ERR_FAILURE, @INIT_TRANCOUNT);
		
		IF	(@INIT_TRANCOUNT = 0)
			BEGIN TRAN
		
		BEGIN
		
			IF	(		ISNULL(@RaidDungeonDataID,	-1)	<= 0
					OR	ISNULL(@ProgressStep,		-1)	<= 0
					OR	ISNULL(@ExpirationTime,		-1)	<= 0
				)
				RAISERROR(N'invalid parameter, raidDungeonDataId:0x%I64X, progressStep:%d, expirationTime:0x%I64X', 16, @ERR_FAILURE, @RaidDungeonDataID, @ProgressStep, @ExpirationTime);

			INSERT	dbo.RaidDungeon
					(RaidDungeonDataID, ProgressStep, ExpirationTime, RegistrationTime)
			VALUES
					(@RaidDungeonDataID, @ProgressStep, @ExpirationTime, GETDATE());
			SET		@RaidDungeonID = SCOPE_IDENTITY();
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

