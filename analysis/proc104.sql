-- ===========================================================
-- Title		:	usp_InsertSeasonContentsGuildCombatRecord
-- Author		:	ÃßÀ±½Ä / Yoon-shik Choo (soulmate@ncsoft.com)
-- Create date	:	
-- Description	:	
-- ===========================================================
CREATE PROC dbo.usp_InsertSeasonContentsGuildCombatRecord
(
	@GuildID						BIGINT,
	@SeasonContentsType				SMALLINT,
	@SeasonContentsScheduleNumber	SMALLINT,
	@Win							INT,
	@Draw							INT,
	@Lose							INT,
	@WinningStreak					INT,
	@LongestWinningStreak			INT,
	@RatingScore					INT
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
			IF	(	ISNULL(@GuildID							, -1)	< 1
				OR	ISNULL(@SeasonContentsScheduleNumber	, -1)	< 1
				OR	ISNULL(@SeasonContentsType				, -1)	< 1
				OR	ISNULL(@Win								, -1)	< 0
				OR	ISNULL(@Draw							, -1)	< 0
				OR	ISNULL(@Lose							, -1)	< 0
				OR	ISNULL(@WinningStreak					, -1)	< 0
				OR	ISNULL(@LongestWinningStreak			, -1)	< 0
				OR	ISNULL(@RatingScore						, -1)	< 0
			)
			RAISERROR(N'invalid parameter, guildId:0x%I64X, seasonContentsScheduleNumber:%d, seasonContentsType:%d, win:%d, draw:%d, lose:%d, winningStreak:%d, longestWinningStreak:%d, ratingScore:%d',
						16, @ERR_FAILURE, @GuildID, @SeasonContentsScheduleNumber, @SeasonContentsType, @Win, @Draw, @Lose, @WinningStreak, @LongestWinningStreak, @RatingScore);


		IF	(@INIT_TRANCOUNT = 0)
			BEGIN TRAN

		BEGIN
			INSERT	dbo.SeasonContentsGuildCombatRecord
					(GuildID, SeasonContentsType, SeasonContentsScheduleNumber, Win, Draw, Lose, WinningStreak, LongestWinningStreak, RatingScore)
			VALUES	(@GuildID, @SeasonContentsType, @SeasonContentsScheduleNumber, @Win, @Draw, @Lose, @WinningStreak, @LongestWinningStreak, @RatingScore);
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
			RAISERROR(N'[%s], %s', @ERR_SEVERITY, @ERR_CODE, @ERR_PROCEDURE, @ERR_MESSAGE);
		ELSE
			RAISERROR(@ERR_MESSAGE, @ERR_SEVERITY, @ERR_CODE);

		RETURN @ERR_CODE;
	END CATCH
END

