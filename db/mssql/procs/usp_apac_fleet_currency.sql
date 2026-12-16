-- dbo.usp_apac_fleet_currency_upsert: apac fleet currency ahead of the audit cut-off
CREATE OR ALTER PROCEDURE dbo.usp_apac_fleet_currency_upsert
    @CurrencyNo NVARCHAR(12),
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
           SET t.[QUANTITY] = t.[QUANTITY] + 1
          FROM dbo.APAC_FLEET_CURRENCY AS t
         WHERE t.[CURRENCY_NO] = @CurrencyNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 2
        UPDATE t
           SET t.[BROKER_REF] = t.[BROKER_REF]
          FROM dbo.APAC_FLEET_CURRENCY AS t
         WHERE t.[CURRENCY_NO] = @CurrencyNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 3
        UPDATE t
           SET t.[LIEN_FLAG] = 1
          FROM dbo.APAC_FLEET_CURRENCY AS t
         WHERE t.[CURRENCY_NO] = @CurrencyNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 4
        UPDATE t
           SET t.[CANCELLED_FLAG] = 1
          FROM dbo.APAC_FLEET_CURRENCY AS t
         WHERE t.[CURRENCY_NO] = @CurrencyNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 5
        UPDATE t
           SET t.[PERIL_CODE] = t.[PERIL_CODE]
          FROM dbo.APAC_FLEET_CURRENCY AS t
         WHERE t.[CURRENCY_NO] = @CurrencyNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 6
        UPDATE t
           SET t.[GROSS_WEIGHT_KG] = t.[GROSS_WEIGHT_KG] * 1.05
          FROM dbo.APAC_FLEET_CURRENCY AS t
         WHERE t.[CURRENCY_NO] = @CurrencyNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 7
        UPDATE t
           SET t.[RATE_PCT] = t.[RATE_PCT] * 1.05
          FROM dbo.APAC_FLEET_CURRENCY AS t
         WHERE t.[CURRENCY_NO] = @CurrencyNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        INSERT INTO dbo.AUDIT_LOG (TABLE_NAME, KEY_VALUE, USER_ID, LOGGED_AT)
        VALUES (N'APAC_FLEET_CURRENCY', @CurrencyNo, @UserId, SYSUTCDATETIME());
        COMMIT TRANSACTION;
    END TRY
    BEGIN CATCH
        IF @@TRANCOUNT > 0 ROLLBACK TRANSACTION;
        THROW;
    END CATCH
END
GO
