-- ===========================================================
-- Title		:	usp_UpdateMileageDepositStateToTheDepositSuccess
-- Author		:	Youngsu Cho (zerosu@ncsoft.com)
-- Create date	:	2015-02-10
-- Description	:	
-- ===========================================================
CREATE PROCEDURE dbo.usp_UpdateMileageDepositStateToTheDepositSuccess
(
	@MileageDepositID	BIGINT,
	@DepositSuccessNo	BIGINT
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
		IF	(	ISNULL(@MileageDepositID, -1) <= 0
				OR	ISNULL(@DepositSuccessNo, -1) <= 0	)
			RAISERROR(N'invalid parameter, mileageDepositId:0x%I64X, depositSuccessNo:0x%I64X', 16, @ERR_FAILURE, @MileageDepositID, @DepositSuccessNo);

		IF	(@INIT_TRANCOUNT = 0)
			BEGIN TRAN

		BEGIN
			INSERT	dbo.MileageDepositArchive
					(
					MileageDepositID, PCID, WorldID, GameAccontID, MileagePlanID,
					MileageExpirationTime, BaseMileage, BonusMileage, RegistrationTime, DepositSuccessNo, IsExpiration, ArchiveTime
					)
			SELECT	MileageDepositID, PCID, WorldID, GameAccontID, MileagePlanID,
					MileageExpirationTime, BaseMileage, BonusMileage, RegistrationTime, @DepositSuccessNo, 0, GETDATE()
			FROM	(
						DELETE	dbo.MileageDeposit
						OUTPUT	deleted.MileageDepositID, deleted.PCID, deleted.WorldID, deleted.GameAccontID, deleted.MileagePlanID,
								deleted.MileageExpirationTime, deleted.BaseMileage, deleted.BonusMileage, deleted.RegistrationTime
						WHERE	MileageDepositID = @MileageDepositID
						AND		DepositState	 = 2
					)
					AS DeletedList (
						MileageDepositID, PCID, WorldID, GameAccontID, MileagePlanID,
						MileageExpirationTime, BaseMileage, BonusMileage, RegistrationTime
					);
			IF	(@@ROWCOUNT != 1)
				RAISERROR(N'failed to archive mileageDeposit, mileageDepositId:0x%I64X, depositSuccessNo:0x%I64X', 16, @ERR_FAILURE, @MileageDepositID, @DepositSuccessNo);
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

