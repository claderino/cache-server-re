-- ===========================================================
-- Title		:	usp_AbortCraft
-- Author		:	ÃßÀ±½Ä / Choo YoonShik (soulmate@ncsoft.com)
-- Create date	:	2016-11-18
-- Description	:	
-- ===========================================================
CREATE PROCEDURE dbo.usp_AbortCraft
(
	@PCID			BIGINT,
	@CraftID		BIGINT
)
AS
BEGIN
	SET NOCOUNT, XACT_ABORT ON;
	
	DECLARE	@INIT_TRANCOUNT			INT	= @@TRANCOUNT,
			-- Error Code
			@ERR_SUCCESS			INT = 0,
			@ERR_FAILURE			INT = 1,
			@ERR_NO_DATA			INT	= 2;
	
	BEGIN TRY
		-- Transaction validity check
		IF	(@@NESTLEVEL = 1 AND @INIT_TRANCOUNT > 0)
			RAISERROR(N'invalid initial transaction, init trancount:%d', 16, @ERR_FAILURE, @INIT_TRANCOUNT);
		
		-- Parameter validity check
		IF	(	ISNULL(@PCID, -1) <= 0
				OR	ISNULL(@CraftID, -1) <= 0	)
			RAISERROR(N'invalid parameter, pcId:0x%I64X, craftId:0x%I64X', 16, @ERR_FAILURE,
											@PCID, @CraftID);
		
		IF	(@INIT_TRANCOUNT = 0)
			BEGIN TRAN
		
		BEGIN
			IF	NOT EXISTS	(	SELECT	1
								FROM	dbo.Craft
								WHERE	PCID	= @PCID
								AND		CraftID	= @CraftID
								AND		CraftState = 2
								AND		EndTime > GETDATE()	)
				RAISERROR(N'no proper craft data, pcId:0x%I64X, craftId:0x%I64X', 16, @ERR_NO_DATA, 
											@PCID, @CraftID);
			
			
			INSERT INTO dbo.CraftArchive
				(
					CraftID, RecipeID, PCID, UnionType, StartTime, EndTime, CraftState, RegistrationTime,LastUpdateTime, RewardExp,
					ItemDataID_1, ItemLevel_1, ItemAmount_1, 
					ItemDataID_2, ItemLevel_2, ItemAmount_2, 
					ItemDataID_3, ItemLevel_3, ItemAmount_3, 
					ItemDataID_4, ItemLevel_4, ItemAmount_4, 
					ItemDataID_5, ItemLevel_5, ItemAmount_5,
					ArchiveTime
				)
			SELECT 
				CraftID, RecipeID, PCID, UnionType, StartTime, EndTime, 5, RegistrationTime,LastUpdateTime, RewardExp,
					ItemDataID_1, ItemLevel_1, ItemAmount_1, 
					ItemDataID_2, ItemLevel_2, ItemAmount_2, 
					ItemDataID_3, ItemLevel_3, ItemAmount_3, 
					ItemDataID_4, ItemLevel_4, ItemAmount_4, 
					ItemDataID_5, ItemLevel_5, ItemAmount_5,
					GETDATE()
			FROM dbo.Craft (NOLOCK)
			WHERE CraftID = @CraftID
			AND		CraftState			= 2;
			
			IF	(@@ROWCOUNT != 1)
				RAISERROR(N'failed to archive craft data, pcId:0x%I64X, craftId:0x%I64X', 16, @ERR_FAILURE, @PCID, @CraftID);

			DELETE dbo.Craft 
			WHERE CraftID = @CraftID
			AND		CraftState			= 2;
			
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


