-- ===========================================================
-- Title		:	usp_ContractGuildUniform
-- Author		:	ÀÌÃ¢¿ë / Chang-yong Lee (sibukano@ncsoft.com)
-- Create date	:	2014-02-26
-- Description	:	
-- ===========================================================
CREATE PROCEDURE dbo.usp_ContractGuildUniform
(
	@PCID					BIGINT,
	@TransactionType		INT,
	@GuildID				BIGINT,
	@BaseParam1				SMALLINT,
	@BaseParam2				SMALLINT,
	@BaseParam3				SMALLINT,
	@BaseParam4				SMALLINT,
	@BaseParam5				SMALLINT,
	@BaseParam6				SMALLINT,
	@BaseParam7				SMALLINT,
	@BaseParam8				SMALLINT,
	@BaseParam9				SMALLINT,
	@BaseParam10			SMALLINT,
	@BaseParam11			SMALLINT,
	@BaseParam12			SMALLINT,
	@BaseParam13			SMALLINT,
	@BaseParam14			SMALLINT,
	@BaseParam15			SMALLINT,
	@BaseParam16			SMALLINT,
	@BaseParam17			SMALLINT,
	@BaseParam18			SMALLINT,
	@BaseParam19			SMALLINT,
	@BaseParam20			SMALLINT,
	@BaseParam21			SMALLINT,
	@BaseParam22			SMALLINT,
	@BaseParam23			SMALLINT,
	@BaseParam24			SMALLINT,
	@BaseParam25			SMALLINT,
	@BaseParam26			SMALLINT,
	@BaseParam27			SMALLINT,
	@BaseParam28			SMALLINT,
	@UniformParam1			SMALLINT,
	@UniformParam2			SMALLINT,
	@UniformParam3			SMALLINT,
	@UniformParam4			SMALLINT,
	@UniformParam5			SMALLINT,
	@UniformParam6			SMALLINT,
	@UniformParam7			SMALLINT,
	@UniformParam8			SMALLINT,
	@UniformParam9			SMALLINT,
	@UniformParam10			SMALLINT,
	@UniformParam11			SMALLINT,
	@UniformParam12			SMALLINT,
	@UniformParam13			SMALLINT,
	@UniformParam14			SMALLINT,
	@UniformParam15			SMALLINT,
	@UniformParam16			SMALLINT,
	@UniformParam17			SMALLINT,
	@UniformParam18			SMALLINT,
	@UniformParam19			SMALLINT,
	@UniformParam20			SMALLINT,
	@UniformParam21			SMALLINT,
	@UniformParam22			SMALLINT,
	@UniformParam23			SMALLINT,
	@UniformParam24			SMALLINT,
	@UniformParam25			SMALLINT,
	@UniformParam26			SMALLINT,
	@UniformParam27			SMALLINT,
	@UniformParam28			SMALLINT,
	@UniformRecipeID1		INT,
	@UniformRecipeID2		INT,
	@UniformRecipeID3		INT,
	@UniformRecipeID4		INT,
	@UniformRecipeID5		INT,
	@UniformRecipeID6		INT,
	@UniformRecipeID7		INT,
	@UniformRecipeID8		INT,
	@UniformRecipeID9		INT,
	@UniformRecipeID10		INT,
	@UniformRecipeID11		INT,
	@UniformRecipeID12		INT,
	@UniformRecipeID13		INT,
	@UniformRecipeID14		INT,
	@UniformRecipeID15		INT,
	@UniformRecipeID16		INT,
	@UniformRecipeID17		INT,
	@UniformRecipeID18		INT,
	@UniformRecipeID19		INT,
	@UniformRecipeID20		INT,
	@UniformRecipeID21		INT,
	@UniformRecipeID22		INT,
	@UniformRecipeID23		INT,
	@UniformRecipeID24		INT,
	@UniformRecipeID25		INT,
	@UniformRecipeID26		INT,
	@UniformRecipeID27		INT,
	@UniformRecipeID28		INT,
	@UniformName			NVARCHAR(64),
	@ContractCountLimit		SMALLINT,
	@UniformID				BIGINT		OUTPUT,
	@RegistrationTime		DATETIME	OUTPUT,
	-- Payment 1
	@ItemDataID_1			INT,
	@ItemLevel_1			SMALLINT,
	@ItemAmount_1			INT,
	-- Payment 2
	@ItemDataID_2			INT			= NULL,
	@ItemLevel_2			SMALLINT	= NULL,
	@ItemAmount_2			INT			= NULL,
	-- Payment 3
	@ItemDataID_3			INT			= NULL,
	@ItemLevel_3			SMALLINT	= NULL,
	@ItemAmount_3			INT			= NULL,
	-- Payment 4
	@ItemDataID_4			INT			= NULL,
	@ItemLevel_4			SMALLINT	= NULL,
	@ItemAmount_4			INT			= NULL,
	-- Payment 5
	@ItemDataID_5			INT			= NULL,
	@ItemLevel_5			SMALLINT	= NULL,
	@ItemAmount_5			INT			= NULL,
	-- Payment 6
	@ItemDataID_6			INT			= NULL,
	@ItemLevel_6			SMALLINT	= NULL,
	@ItemAmount_6			INT			= NULL,
	-- Payment 7
	@ItemDataID_7			INT			= NULL,
	@ItemLevel_7			SMALLINT	= NULL,
	@ItemAmount_7			INT			= NULL,
	-- Payment 8
	@ItemDataID_8			INT			= NULL,
	@ItemLevel_8			SMALLINT	= NULL,
	@ItemAmount_8			INT			= NULL,
	-- Payment 9
	@ItemDataID_9			INT			= NULL,
	@ItemLevel_9			SMALLINT	= NULL,
	@ItemAmount_9			INT			= NULL,
	-- Payment 10
	@ItemDataID_10			INT			= NULL,
	@ItemLevel_10			SMALLINT	= NULL,
	@ItemAmount_10			INT			= NULL
)
AS
BEGIN
	SET NOCOUNT, XACT_ABORT ON;
	
	SELECT	@UniformID			= 0,
			@RegistrationTime	= NULL;
	
	DECLARE	@INIT_TRANCOUNT					INT	= @@TRANCOUNT,
			-- Error Code
			@ERR_SUCCESS					INT = 0,
			@ERR_FAILURE					INT = 1,
			@ERR_CONTRACT_QUOTA_OVERFLOW	INT = 2;
	
	BEGIN TRY
		-- Transaction validity check
		IF	(@@NESTLEVEL = 1 AND @INIT_TRANCOUNT > 0)
			RAISERROR(N'invalid initial transaction, init trancount:%d', 16, @ERR_FAILURE, @INIT_TRANCOUNT);
		
		-- Parameter validity check
		IF	(	ISNULL(@PCID, -1) <= 0
				OR	ISNULL(@TransactionType, -1) <= 0
				OR	ISNULL(@GuildID, -1) <= 0
				OR	ISNULL(@BaseParam1, 0) = 0
				OR	ISNULL(@BaseParam2, 0) = 0
				OR	ISNULL(@BaseParam3, 0) = 0
				OR	ISNULL(@BaseParam4, 0) = 0
				OR	ISNULL(@BaseParam5, 0) = 0
				OR	ISNULL(@BaseParam6, 0) = 0
				OR	ISNULL(@BaseParam7, 0) = 0
				OR	ISNULL(@BaseParam8, 0) = 0
				OR	ISNULL(@BaseParam9, 0) = 0
				OR	ISNULL(@BaseParam10, 0) = 0
				OR	ISNULL(@BaseParam11, 0) = 0
				OR	ISNULL(@BaseParam12, 0) = 0
				OR	ISNULL(@BaseParam13, 0) = 0
				OR	ISNULL(@BaseParam14, 0) = 0
				OR	ISNULL(@BaseParam15, 0) = 0
				OR	ISNULL(@BaseParam16, 0) = 0
				OR	ISNULL(@BaseParam17, 0) = 0
				OR	ISNULL(@BaseParam18, 0) = 0
				OR	ISNULL(@BaseParam19, 0) = 0
				OR	ISNULL(@BaseParam20, 0) = 0
				OR	ISNULL(@BaseParam21, 0) = 0
				OR	ISNULL(@BaseParam22, 0) = 0
				OR	ISNULL(@BaseParam23, 0) = 0
				OR	ISNULL(@BaseParam24, 0) = 0
				OR	ISNULL(@BaseParam25, 0) = 0
				OR	ISNULL(@BaseParam26, 0) = 0
				OR	ISNULL(@BaseParam27, 0) = 0
				OR	ISNULL(@BaseParam28, 0) = 0
				OR	ISNULL(@UniformParam1, 0) = 0
				OR	ISNULL(@UniformParam2, 0) = 0
				OR	ISNULL(@UniformParam3, 0) = 0
				OR	ISNULL(@UniformParam4, 0) = 0
				OR	ISNULL(@UniformParam5, 0) = 0
				OR	ISNULL(@UniformParam6, 0) = 0
				OR	ISNULL(@UniformParam7, 0) = 0
				OR	ISNULL(@UniformParam8, 0) = 0
				OR	ISNULL(@UniformParam9, 0) = 0
				OR	ISNULL(@UniformParam10, 0) = 0
				OR	ISNULL(@UniformParam11, 0) = 0
				OR	ISNULL(@UniformParam12, 0) = 0
				OR	ISNULL(@UniformParam13, 0) = 0
				OR	ISNULL(@UniformParam14, 0) = 0
				OR	ISNULL(@UniformParam15, 0) = 0
				OR	ISNULL(@UniformParam16, 0) = 0
				OR	ISNULL(@UniformParam17, 0) = 0
				OR	ISNULL(@UniformParam18, 0) = 0
				OR	ISNULL(@UniformParam19, 0) = 0
				OR	ISNULL(@UniformParam20, 0) = 0
				OR	ISNULL(@UniformParam21, 0) = 0
				OR	ISNULL(@UniformParam22, 0) = 0
				OR	ISNULL(@UniformParam23, 0) = 0
				OR	ISNULL(@UniformParam24, 0) = 0
				OR	ISNULL(@UniformParam25, 0) = 0
				OR	ISNULL(@UniformParam26, 0) = 0
				OR	ISNULL(@UniformParam27, 0) = 0
				OR	ISNULL(@UniformParam28, 0) = 0
				OR	ISNULL(@UniformRecipeID1, 0) = 0
				OR	ISNULL(@UniformRecipeID2, 0) = 0
				OR	ISNULL(@UniformRecipeID3, 0) = 0
				OR	ISNULL(@UniformRecipeID4, 0) = 0
				OR	ISNULL(@UniformRecipeID5, 0) = 0
				OR	ISNULL(@UniformRecipeID6, 0) = 0
				OR	ISNULL(@UniformRecipeID7, 0) = 0
				OR	ISNULL(@UniformRecipeID8, 0) = 0
				OR	ISNULL(@UniformRecipeID9, 0) = 0
				OR	ISNULL(@UniformRecipeID10, 0) = 0
				OR	ISNULL(@UniformRecipeID11, 0) = 0
				OR	ISNULL(@UniformRecipeID12, 0) = 0
				OR	ISNULL(@UniformRecipeID13, 0) = 0
				OR	ISNULL(@UniformRecipeID14, 0) = 0
				OR	ISNULL(@UniformRecipeID15, 0) = 0
				OR	ISNULL(@UniformRecipeID16, 0) = 0
				OR	ISNULL(@UniformRecipeID17, 0) = 0
				OR	ISNULL(@UniformRecipeID18, 0) = 0
				OR	ISNULL(@UniformRecipeID19, 0) = 0
				OR	ISNULL(@UniformRecipeID20, 0) = 0
				OR	ISNULL(@UniformRecipeID21, 0) = 0
				OR	ISNULL(@UniformRecipeID22, 0) = 0
				OR	ISNULL(@UniformRecipeID23, 0) = 0
				OR	ISNULL(@UniformRecipeID24, 0) = 0
				OR	ISNULL(@UniformRecipeID25, 0) = 0
				OR	ISNULL(@UniformRecipeID26, 0) = 0
				OR	ISNULL(@UniformRecipeID27, 0) = 0
				OR	ISNULL(@UniformRecipeID28, 0) = 0
				OR	ISNULL(@UniformName, N'') = N''
				OR	ISNULL(@ContractCountLimit, -1) <= 0	)
			RAISERROR(N'invalid parameter, pcId:0x%I64X, transactionType:%d, guildId:0x%I64X, contractCountLimit:%d', 16, @ERR_FAILURE,
											@PCID, @TransactionType, @GuildID, @ContractCountLimit);
		
		DECLARE	@payment	TABLE
		(
			ItemDataID		INT			NOT NULL	CHECK	(ItemDataID >= 0),
			ItemLevel		SMALLINT	NOT NULL	CHECK	(ItemLevel >= 0),
			ItemAmount		INT			NOT NULL	CHECK	(ItemAmount > 0),
			PRIMARY KEY CLUSTERED (ItemDataID ASC, ItemLevel ASC)
		);
		
		DECLARE	@itemCount		INT	= 0,
				@resultCount	INT	= 0;
		
		INSERT INTO @payment (
			ItemDataID,
			ItemLevel,
			ItemAmount
		)
		SELECT	ItemDataID,
				ItemLevel,
				ItemAmount
		FROM	(
					VALUES
					(@ItemDataID_1,		@ItemLevel_1,	@ItemAmount_1),
					(@ItemDataID_2,		@ItemLevel_2,	@ItemAmount_2),
					(@ItemDataID_3,		@ItemLevel_3,	@ItemAmount_3),
					(@ItemDataID_4,		@ItemLevel_4,	@ItemAmount_4),
					(@ItemDataID_5,		@ItemLevel_5,	@ItemAmount_5),
					(@ItemDataID_6,		@ItemLevel_6,	@ItemAmount_6),
					(@ItemDataID_7,		@ItemLevel_7,	@ItemAmount_7),
					(@ItemDataID_8,		@ItemLevel_8,	@ItemAmount_8),
					(@ItemDataID_9,		@ItemLevel_9,	@ItemAmount_9),
					(@ItemDataID_10,	@ItemLevel_10,	@ItemAmount_10)
				)	Parameter
					(
						ItemDataID,
						ItemLevel,
						ItemAmount
					)
		WHERE	COALESCE(ItemDataID, ItemLevel, ItemAmount) IS NOT NULL;
		SET	@itemCount	= @@ROWCOUNT;
		IF	(@itemCount = 0)
			RAISERROR(N'invalid payment parameter, pcId:0x%I64X, transactionType:%d, guildId:0x%I64X, itemCount:%d', 16, @ERR_FAILURE, @PCID, @TransactionType, @GuildID, @itemCount);
		
		IF	(@INIT_TRANCOUNT = 0)
			BEGIN TRAN
		
		BEGIN
			DECLARE	@ret					INT			= @ERR_FAILURE,
					@currentContractCount	SMALLINT	= 0;
			
			SET		@RegistrationTime	= GETDATE();
			
			UPDATE	dbo.GuildUniformCount
			SET		@currentContractCount	= ContractCount,
					ContractCount			+= 1
			WHERE	GuildID					= @GuildID;
			IF	(@@ROWCOUNT != 1)
				RAISERROR(N'there is no such guild, pcId:0x%I64X, transactionType:%d, guildId:0x%I64X', 16, @ERR_FAILURE, @PCID, @TransactionType, @GuildID);
			
			IF	(@currentContractCount >= @ContractCountLimit)
				RAISERROR(N'contract quota overflow, pcId:0x%I64X, transactionType:%d, guildId:0x%I64X, currentContractCount:%d, contractCountLimit:%d', 16, @ERR_CONTRACT_QUOTA_OVERFLOW,
															@PCID, @TransactionType, @GuildID, @currentContractCount, @ContractCountLimit);
			
			UPDATE	dbo.GuildBank
			SET		GuildBank.ItemAmount	-= Payment.ItemAmount
			FROM	(
						SELECT	ItemDataID,
								ItemLevel,
								ItemAmount
						FROM	@payment
					)	Payment
					INNER LOOP JOIN
					dbo.GuildBank	WITH	(FORCESEEK)
					ON	GuildBank.GuildID		= @GuildID
					AND	GuildBank.ItemDataID	= Payment.ItemDataID
					AND	GuildBank.ItemLevel		= Payment.ItemLevel
					AND	GuildBank.ItemAmount	>= Payment.ItemAmount;
			SET	@resultCount = @@ROWCOUNT;
			IF	(@itemCount != @resultCount)
				RAISERROR(N'failed to update guild bank balance; result count is not same, pcId:0x%I64X, transactionType:%d, guildId:0x%I64X, itemCount:%d, resultCount:%d', 16, @ERR_FAILURE,
																							@PCID, @TransactionType, @GuildID, @itemCount, @resultCount);
			
			INSERT INTO dbo.GuildUniform (
				GuildID,
				BaseParam1,        BaseParam2,        BaseParam3,        BaseParam4,        BaseParam5,        BaseParam6,        BaseParam7,        BaseParam8,        BaseParam9,        BaseParam10,
				BaseParam11,       BaseParam12,       BaseParam13,       BaseParam14,       BaseParam15,       BaseParam16,       BaseParam17,       BaseParam18,       BaseParam19,       BaseParam20,
				BaseParam21,       BaseParam22,       BaseParam23,       BaseParam24,       BaseParam25,       BaseParam26,       BaseParam27,       BaseParam28,
				UniformParam1,     UniformParam2,     UniformParam3,     UniformParam4,     UniformParam5,     UniformParam6,     UniformParam7,     UniformParam8,     UniformParam9,     UniformParam10,
				UniformParam11,    UniformParam12,    UniformParam13,    UniformParam14,    UniformParam15,    UniformParam16,    UniformParam17,    UniformParam18,    UniformParam19,    UniformParam20,
				UniformParam21,    UniformParam22,    UniformParam23,    UniformParam24,    UniformParam25,    UniformParam26,    UniformParam27,    UniformParam28,
				UniformRecipeID1,  UniformRecipeID2,  UniformRecipeID3,  UniformRecipeID4,  UniformRecipeID5,  UniformRecipeID6,  UniformRecipeID7,  UniformRecipeID8,  UniformRecipeID9,  UniformRecipeID10,
				UniformRecipeID11, UniformRecipeID12, UniformRecipeID13, UniformRecipeID14, UniformRecipeID15, UniformRecipeID16, UniformRecipeID17, UniformRecipeID18, UniformRecipeID19, UniformRecipeID20,
				UniformRecipeID21, UniformRecipeID22, UniformRecipeID23, UniformRecipeID24, UniformRecipeID25, UniformRecipeID26, UniformRecipeID27, UniformRecipeID28,
				UniformName,
				CraftStartTime,
				CraftEndTime,
				UniformState,
				IsFree,
				RegistrationTime,
				LastStateUpdateTime
			)
			VALUES (
				@GuildID,
				@BaseParam1,        @BaseParam2,        @BaseParam3,        @BaseParam4,        @BaseParam5,        @BaseParam6,        @BaseParam7,        @BaseParam8,        @BaseParam9,        @BaseParam10,
				@BaseParam11,       @BaseParam12,       @BaseParam13,       @BaseParam14,       @BaseParam15,       @BaseParam16,       @BaseParam17,       @BaseParam18,       @BaseParam19,       @BaseParam20,
				@BaseParam21,       @BaseParam22,       @BaseParam23,       @BaseParam24,       @BaseParam25,       @BaseParam26,       @BaseParam27,       @BaseParam28,
				@UniformParam1,     @UniformParam2,     @UniformParam3,     @UniformParam4,     @UniformParam5,     @UniformParam6,     @UniformParam7,     @UniformParam8,     @UniformParam9,     @UniformParam10,
				@UniformParam11,    @UniformParam12,    @UniformParam13,    @UniformParam14,    @UniformParam15,    @UniformParam16,    @UniformParam17,    @UniformParam18,    @UniformParam19,    @UniformParam20,
				@UniformParam21,    @UniformParam22,    @UniformParam23,    @UniformParam24,    @UniformParam25,    @UniformParam26,    @UniformParam27,    @UniformParam28,
				@UniformRecipeID1,  @UniformRecipeID2,  @UniformRecipeID3,  @UniformRecipeID4,  @UniformRecipeID5,  @UniformRecipeID6,  @UniformRecipeID7,  @UniformRecipeID8,  @UniformRecipeID9,  @UniformRecipeID10,
				@UniformRecipeID11, @UniformRecipeID12, @UniformRecipeID13, @UniformRecipeID14, @UniformRecipeID15, @UniformRecipeID16, @UniformRecipeID17, @UniformRecipeID18, @UniformRecipeID19, @UniformRecipeID20,
				@UniformRecipeID21, @UniformRecipeID22, @UniformRecipeID23, @UniformRecipeID24, @UniformRecipeID25, @UniformRecipeID26, @UniformRecipeID27, @UniformRecipeID28,
				@UniformName,
				NULL,
				NULL,
				1,
				0,
				@RegistrationTime,
				@RegistrationTime
			);
			SET	@UniformID = SCOPE_IDENTITY();
			
			DECLARE	@logTime	DATETIME	= @RegistrationTime;
			
			INSERT INTO dbo.GuildBankLog (
				GuildID,
				PCID,
				TransactionType,
				ItemDataID,
				ItemLevel,
				ItemAmount,
				LogTime
			)
			SELECT	@GuildID,
					@PCID,
					@TransactionType,
					ItemDataID,
					ItemLevel,
					ItemAmount,
					@logTime
			FROM	@payment;
			IF	(@itemCount != @@ROWCOUNT)
				RAISERROR(N'failed to write guild bank log, pcId:0x%I64X, transactionType:%d, guildId:0x%I64X', 16, @ERR_FAILURE, @PCID, @TransactionType, @GuildID);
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

