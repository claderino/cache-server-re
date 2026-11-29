-- ===========================================================
-- Title		:	usp_AbandonGuildUniform
-- Author		:	ÀÌÃ¢¿ë / Chang-yong Lee (sibukano@ncsoft.com)
-- Create date	:	2014-03-13
-- Description	:	
-- ===========================================================
CREATE PROCEDURE dbo.usp_AbandonGuildUniform
(
	@GuildID		BIGINT,
	@UniformID		BIGINT,
	@PCID			BIGINT
)
AS
BEGIN
	SET NOCOUNT, XACT_ABORT ON;
	
	DECLARE	@INIT_TRANCOUNT			INT	= @@TRANCOUNT,
			-- Error Code
			@ERR_SUCCESS			INT = 0,
			@ERR_FAILURE			INT = 1,
			@ERR_NOT_GUILD_LEADER	INT	= 2;
	
	BEGIN TRY
		-- Transaction validity check
		IF	(@@NESTLEVEL = 1 AND @INIT_TRANCOUNT > 0)
			RAISERROR(N'invalid initial transaction, init trancount:%d', 16, @ERR_FAILURE, @INIT_TRANCOUNT);
		
		-- Parameter validity check
		IF	(	ISNULL(@GuildID, -1) <= 0
				OR	ISNULL(@UniformID, -1) <= 0
				OR	ISNULL(@PCID, -1) <= 0	)
			RAISERROR(N'invalid parameter, guildId:0x%I64X, uniformId:0x%I64X, pcId:0x%I64X', 16, @ERR_FAILURE, @GuildID, @UniformID, @PCID);
		
		IF	(@INIT_TRANCOUNT = 0)
			BEGIN TRAN
		
		BEGIN
			IF	NOT EXISTS	(	SELECT	1
								FROM	dbo.Guild
								WITH	(REPEATABLEREAD, FORCESEEK)
								WHERE	GuildID			= @GuildID
								AND		GuildLeaderPCID	= @PCID	)
				RAISERROR(N'pcid is not guild leader, guildId:0x%I64X, uniformId:0x%I64X, pcId:0x%I64X', 16, @ERR_NOT_GUILD_LEADER, @GuildID, @UniformID, @PCID);
			
			UPDATE	dbo.GuildUniformCount
			SET		ContractCount	-= 1
			WHERE	GuildID			= @GuildID;
			IF	(@@ROWCOUNT != 1)
				RAISERROR(N'failed to update guild uniform contract count, guildId:0x%I64X, uniformId:0x%I64X, pcId:0x%I64X', 16, @ERR_FAILURE, @GuildID, @UniformID, @PCID);
			
			UPDATE	dbo.GuildUniform
			SET		UniformState		= 6,
					LastStateUpdateTime	= GETDATE()
			WHERE	UniformID			= @UniformID
			AND		GuildID				= @GuildID
			AND		UniformState		= 1;
			IF	(@@ROWCOUNT != 1)
				RAISERROR(N'failed to update guild uniform state, guildId:0x%I64X, uniformId:0x%I64X, pcId:0x%I64X', 16, @ERR_FAILURE, @GuildID, @UniformID, @PCID);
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

