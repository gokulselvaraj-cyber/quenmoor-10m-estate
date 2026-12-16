-- dbo.usp_apac_storage_premium_recalc: apac storage premium for sanction screening
CREATE OR ALTER PROCEDURE dbo.usp_apac_storage_premium_recalc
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
           SET t.[LINE_COUNT] = t.[LINE_COUNT] + 1
          FROM dbo.APAC_STORAGE_PREMIUM AS t
         WHERE t.[PREMIUM_NO] = @PremiumNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 2
        UPDATE t
           SET t.[REMARKS] = t.[REMARKS]
          FROM dbo.APAC_STORAGE_PREMIUM AS t
         WHERE t.[PREMIUM_NO] = @PremiumNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 3
        UPDATE t
           SET t.[QUANTITY] = t.[QUANTITY] + 1
          FROM dbo.APAC_STORAGE_PREMIUM AS t
         WHERE t.[PREMIUM_NO] = @PremiumNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 4
        UPDATE t
           SET t.[RATE_PCT] = t.[RATE_PCT] * 1.00
          FROM dbo.APAC_STORAGE_PREMIUM AS t
         WHERE t.[PREMIUM_NO] = @PremiumNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 5
        UPDATE t
           SET t.[CURRENCY_CODE] = t.[CURRENCY_CODE]
          FROM dbo.APAC_STORAGE_PREMIUM AS t
         WHERE t.[PREMIUM_NO] = @PremiumNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 6
        UPDATE t
           SET t.[SURVEYOR_REF] = t.[SURVEYOR_REF]
          FROM dbo.APAC_STORAGE_PREMIUM AS t
         WHERE t.[PREMIUM_NO] = @PremiumNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 7
        UPDATE t
           SET t.[PORT_OF_LOADING] = t.[PORT_OF_LOADING]
          FROM dbo.APAC_STORAGE_PREMIUM AS t
         WHERE t.[PREMIUM_NO] = @PremiumNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 8
        UPDATE t
           SET t.[LIEN_FLAG] = 1
          FROM dbo.APAC_STORAGE_PREMIUM AS t
         WHERE t.[PREMIUM_NO] = @PremiumNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 9
        UPDATE t
           SET t.[GROSS_AMOUNT] = t.[GROSS_AMOUNT] * 0.95
          FROM dbo.APAC_STORAGE_PREMIUM AS t
         WHERE t.[PREMIUM_NO] = @PremiumNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        INSERT INTO dbo.AUDIT_LOG (TABLE_NAME, KEY_VALUE, USER_ID, LOGGED_AT)
        VALUES (N'APAC_STORAGE_PREMIUM', @PremiumNo, @UserId, SYSUTCDATETIME());
        COMMIT TRANSACTION;
    END TRY
    BEGIN CATCH
        IF @@TRANCOUNT > 0 ROLLBACK TRANSACTION;
        THROW;
    END CATCH
END
GO
