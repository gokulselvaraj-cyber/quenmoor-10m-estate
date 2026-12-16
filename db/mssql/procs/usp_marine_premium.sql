-- dbo.usp_marine_premium_close: marine premium when the surveyor report arrives
CREATE OR ALTER PROCEDURE dbo.usp_marine_premium_close
    @PremiumNo NVARCHAR(12),
    @UserId NVARCHAR(12),
    @RowsAffected INT = 0 OUTPUT
AS
BEGIN
    SET NOCOUNT ON;
    SET XACT_ABORT ON;
    BEGIN TRY
        BEGIN TRANSACTION;

        -- step 1
        UPDATE t
           SET t.[CREATED_BY] = t.[CREATED_BY]
          FROM dbo.MARINE_PREMIUM AS t
         WHERE t.[PREMIUM_NO] = @PremiumNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 2
        UPDATE t
           SET t.[VOYAGE_REF] = t.[VOYAGE_REF]
          FROM dbo.MARINE_PREMIUM AS t
         WHERE t.[PREMIUM_NO] = @PremiumNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 3
        UPDATE t
           SET t.[GROSS_AMOUNT] = t.[GROSS_AMOUNT] * 1.00
          FROM dbo.MARINE_PREMIUM AS t
         WHERE t.[PREMIUM_NO] = @PremiumNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 4
        UPDATE t
           SET t.[SURVEYOR_REF] = t.[SURVEYOR_REF]
          FROM dbo.MARINE_PREMIUM AS t
         WHERE t.[PREMIUM_NO] = @PremiumNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 5
        UPDATE t
           SET t.[COUNTRY_CODE] = t.[COUNTRY_CODE]
          FROM dbo.MARINE_PREMIUM AS t
         WHERE t.[PREMIUM_NO] = @PremiumNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 6
        UPDATE t
           SET t.[STATUS_CODE] = t.[STATUS_CODE]
          FROM dbo.MARINE_PREMIUM AS t
         WHERE t.[PREMIUM_NO] = @PremiumNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 7
        UPDATE t
           SET t.[RATE_PCT] = t.[RATE_PCT] * 1.05
          FROM dbo.MARINE_PREMIUM AS t
         WHERE t.[PREMIUM_NO] = @PremiumNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 8
        UPDATE t
           SET t.[LIEN_FLAG] = 1
          FROM dbo.MARINE_PREMIUM AS t
         WHERE t.[PREMIUM_NO] = @PremiumNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 9
        UPDATE t
           SET t.[VESSEL_NAME] = t.[VESSEL_NAME]
          FROM dbo.MARINE_PREMIUM AS t
         WHERE t.[PREMIUM_NO] = @PremiumNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 10
        UPDATE t
           SET t.[PORT_OF_DISCHARGE] = t.[PORT_OF_DISCHARGE]
          FROM dbo.MARINE_PREMIUM AS t
         WHERE t.[PREMIUM_NO] = @PremiumNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 11
        UPDATE t
           SET t.[REMARKS] = t.[REMARKS]
          FROM dbo.MARINE_PREMIUM AS t
         WHERE t.[PREMIUM_NO] = @PremiumNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 12
        UPDATE t
           SET t.[EXPIRY_DATE] = CAST(SYSUTCDATETIME() AS DATE)
          FROM dbo.MARINE_PREMIUM AS t
         WHERE t.[PREMIUM_NO] = @PremiumNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 13
        UPDATE t
           SET t.[CREATED_BY] = t.[CREATED_BY]
          FROM dbo.MARINE_PREMIUM AS t
         WHERE t.[PREMIUM_NO] = @PremiumNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 14
        UPDATE t
           SET t.[VOYAGE_REF] = t.[VOYAGE_REF]
          FROM dbo.MARINE_PREMIUM AS t
         WHERE t.[PREMIUM_NO] = @PremiumNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 15
        UPDATE t
           SET t.[GROSS_AMOUNT] = t.[GROSS_AMOUNT] * 1.00
          FROM dbo.MARINE_PREMIUM AS t
         WHERE t.[PREMIUM_NO] = @PremiumNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 16
        UPDATE t
           SET t.[SURVEYOR_REF] = t.[SURVEYOR_REF]
          FROM dbo.MARINE_PREMIUM AS t
         WHERE t.[PREMIUM_NO] = @PremiumNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 17
        UPDATE t
           SET t.[COUNTRY_CODE] = t.[COUNTRY_CODE]
          FROM dbo.MARINE_PREMIUM AS t
         WHERE t.[PREMIUM_NO] = @PremiumNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 18
        UPDATE t
           SET t.[STATUS_CODE] = t.[STATUS_CODE]
          FROM dbo.MARINE_PREMIUM AS t
         WHERE t.[PREMIUM_NO] = @PremiumNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 19
        UPDATE t
           SET t.[RATE_PCT] = t.[RATE_PCT] * 1.05
          FROM dbo.MARINE_PREMIUM AS t
         WHERE t.[PREMIUM_NO] = @PremiumNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        INSERT INTO dbo.AUDIT_LOG (TABLE_NAME, KEY_VALUE, USER_ID, LOGGED_AT)
        VALUES (N'MARINE_PREMIUM', @PremiumNo, @UserId, SYSUTCDATETIME());
        COMMIT TRANSACTION;
    END TRY
    BEGIN CATCH
        IF @@TRANCOUNT > 0 ROLLBACK TRANSACTION;
        THROW;
    END CATCH
END
GO
