-- ===========================================================
-- Title		:	usp_UpdateDuelBotTrainingRoomScore
-- Author		:	Youngsu Cho (zerosu@ncsoft.com)
-- Create date	:	2016-02-24
-- Description	:	
-- ===========================================================
CREATE PROC dbo.usp_UpdateDuelBotTrainingRoomScore
(
	@PCID									BIGINT,
	@DuelBotTrainingRoomVersion				SMALLINT,
	@OppositionDuelBotJob					SMALLINT,
	@OppositionDuelBotGrade1_Achievement	TINYINT,
	@OppositionDuelBotGrade1_Reward			TINYINT,
	@OppositionDuelBotGrade2_Achievement	TINYINT		= 0,
	@OppositionDuelBotGrade2_Reward			TINYINT		= 0,
	@OppositionDuelBotGrade3_Achievement	TINYINT		= 0,
	@OppositionDuelBotGrade3_Reward			TINYINT		= 0,
	@OppositionDuelBotGrade4_Achievement	TINYINT		= 0,
	@OppositionDuelBotGrade4_Reward			TINYINT		= 0,
	@OppositionDuelBotGrade5_Achievement	TINYINT		= 0,
	@OppositionDuelBotGrade5_Reward			TINYINT		= 0,
	@OppositionDuelBotGrade6_Achievement	TINYINT		= 0,
	@OppositionDuelBotGrade6_Reward			TINYINT		= 0,
	@OppositionDuelBotGrade7_Achievement	TINYINT		= 0,
	@OppositionDuelBotGrade7_Reward			TINYINT		= 0,
	@OppositionDuelBotGrade8_Achievement	TINYINT		= 0,
	@OppositionDuelBotGrade8_Reward			TINYINT		= 0,
	@OppositionDuelBotGrade9_Achievement	TINYINT		= 0,
	@OppositionDuelBotGrade9_Reward			TINYINT		= 0,
	@OppositionDuelBotGrade10_Achievement	TINYINT		= 0,
	@OppositionDuelBotGrade10_Reward		TINYINT		= 0
)
AS
BEGIN
	SET NOCOUNT, XACT_ABORT ON
	
	DECLARE	@INIT_TRANCOUNT		INT	= @@TRANCOUNT,
			-- Error Code
			@ERR_SUCCESS		INT = 0,
			@ERR_FAILURE		INT = 1;

		BEGIN TRY

		-- Transaction validity check
		IF	(@@NESTLEVEL = 1 AND @INIT_TRANCOUNT > 0)
			RAISERROR(N'invalid initial transaction, init trancount:%d', 16, @ERR_FAILURE, @INIT_TRANCOUNT);

		-- Parameter validity check
		IF	(		ISNULL(@PCID								, -1)	< 1
				OR	ISNULL(@DuelBotTrainingRoomVersion			, -1)	< 1
				OR	ISNULL(@OppositionDuelBotGrade1_Achievement	, -1)	< 0
				OR	ISNULL(@OppositionDuelBotGrade1_Reward		, -1)	< 0
				OR	@OppositionDuelBotGrade2_Reward						IS NULL
				OR	@OppositionDuelBotGrade3_Achievement				IS NULL
				OR	@OppositionDuelBotGrade3_Reward						IS NULL
				OR	@OppositionDuelBotGrade4_Achievement				IS NULL
				OR	@OppositionDuelBotGrade4_Reward						IS NULL
				OR	@OppositionDuelBotGrade5_Achievement				IS NULL
				OR	@OppositionDuelBotGrade5_Reward						IS NULL
				OR	@OppositionDuelBotGrade6_Achievement				IS NULL
				OR	@OppositionDuelBotGrade6_Reward						IS NULL
				OR	@OppositionDuelBotGrade7_Achievement				IS NULL
				OR	@OppositionDuelBotGrade7_Reward						IS NULL
				OR	@OppositionDuelBotGrade8_Achievement				IS NULL
				OR	@OppositionDuelBotGrade8_Reward						IS NULL
				OR	@OppositionDuelBotGrade9_Achievement				IS NULL
				OR	@OppositionDuelBotGrade9_Reward						IS NULL
				OR	@OppositionDuelBotGrade10_Achievement				IS NULL
				OR	@OppositionDuelBotGrade10_Reward					IS NULL
			)
			RAISERROR(N'invalid parameter, pcId:0x%I64X, duelBotTrainingRoomVersion:%d, oppositionDuelBotJob:%d, oppositionDuelBotGrade1Achievement:%d, oppositionDuelBotGrade1Reward:%d',
						16, @ERR_FAILURE, @PCID, @DuelBotTrainingRoomVersion, @OppositionDuelBotJob, @OppositionDuelBotGrade1_Achievement, @OppositionDuelBotGrade1_Reward);

		IF	(@INIT_TRANCOUNT = 0)
			BEGIN TRAN

		BEGIN
			UPDATE	dbo.DuelBotTrainingRoomScore
			SET		OppositionDuelBotGrade1_Achievement		= @OppositionDuelBotGrade1_Achievement,
					OppositionDuelBotGrade1_Reward			= @OppositionDuelBotGrade1_Reward,
					OppositionDuelBotGrade2_Achievement		= @OppositionDuelBotGrade2_Achievement,
					OppositionDuelBotGrade2_Reward			= @OppositionDuelBotGrade2_Reward,
					OppositionDuelBotGrade3_Achievement		= @OppositionDuelBotGrade3_Achievement,
					OppositionDuelBotGrade3_Reward			= @OppositionDuelBotGrade3_Reward,
					OppositionDuelBotGrade4_Achievement		= @OppositionDuelBotGrade4_Achievement,
					OppositionDuelBotGrade4_Reward			= @OppositionDuelBotGrade4_Reward, 
					OppositionDuelBotGrade5_Achievement		= @OppositionDuelBotGrade5_Achievement,
					OppositionDuelBotGrade5_Reward			= @OppositionDuelBotGrade5_Reward,
					OppositionDuelBotGrade6_Achievement		= @OppositionDuelBotGrade6_Achievement,
					OppositionDuelBotGrade6_Reward			= @OppositionDuelBotGrade6_Reward,
					OppositionDuelBotGrade7_Achievement		= @OppositionDuelBotGrade7_Achievement,
					OppositionDuelBotGrade7_Reward			= @OppositionDuelBotGrade7_Reward,
					OppositionDuelBotGrade8_Achievement		= @OppositionDuelBotGrade8_Achievement,
					OppositionDuelBotGrade8_Reward			= @OppositionDuelBotGrade8_Reward,
					OppositionDuelBotGrade9_Achievement		= @OppositionDuelBotGrade9_Achievement,
					OppositionDuelBotGrade9_Reward			= @OppositionDuelBotGrade9_Reward,
					OppositionDuelBotGrade10_Achievement	= @OppositionDuelBotGrade10_Achievement,
					OppositionDuelBotGrade10_Reward			= @OppositionDuelBotGrade10_Reward
			WHERE	PCID						= @PCID
			AND		DuelBotTrainingRoomVersion	= @DuelBotTrainingRoomVersion
			AND		OppositionDuelBotJob		= @OppositionDuelBotJob;
		END

		IF	(@INIT_TRANCOUNT = 0)
			COMMIT;

		RETURN @ERR_SUCCESS;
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
			RAISERROR(N'%s, %s', @ERR_SEVERITY, @ERR_CODE, @ERR_PROCEDURE, @ERR_MESSAGE);
		ELSE
			RAISERROR(@ERR_MESSAGE, @ERR_SEVERITY, @ERR_CODE);

		RETURN @ERR_CODE;
	END CATCH
END

