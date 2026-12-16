-- dbo.usp_reinsurance_currency_upsert: reinsurance currency for sanction screening
CREATE OR ALTER PROCEDURE dbo.usp_reinsurance_currency_upsert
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
           SET t.[VOYAGE_REF] = t.[VOYAGE_REF]
          FROM dbo.REINSURANCE_CURRENCY AS t
         WHERE t.[CURRENCY_NO] = @CurrencyNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 2
        UPDATE t
           SET t.[TREATY_REF] = t.[TREATY_REF]
          FROM dbo.REINSURANCE_CURRENCY AS t
         WHERE t.[CURRENCY_NO] = @CurrencyNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 3
        UPDATE t
           SET t.[GROSS_WEIGHT_KG] = t.[GROSS_WEIGHT_KG] * 1.00
          FROM dbo.REINSURANCE_CURRENCY AS t
         WHERE t.[CURRENCY_NO] = @CurrencyNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 4
        UPDATE t
           SET t.[SETTLEMENT_DATE] = CAST(SYSUTCDATETIME() AS DATE)
          FROM dbo.REINSURANCE_CURRENCY AS t
         WHERE t.[CURRENCY_NO] = @CurrencyNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 5
        UPDATE t
           SET t.[UPDATED_TS] = SYSUTCDATETIME()
          FROM dbo.REINSURANCE_CURRENCY AS t
         WHERE t.[CURRENCY_NO] = @CurrencyNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 6
        UPDATE t
           SET t.[LINE_COUNT] = t.[LINE_COUNT] + 1
          FROM dbo.REINSURANCE_CURRENCY AS t
         WHERE t.[CURRENCY_NO] = @CurrencyNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 7
        UPDATE t
           SET t.[CURRENCY_CODE] = t.[CURRENCY_CODE]
          FROM dbo.REINSURANCE_CURRENCY AS t
         WHERE t.[CURRENCY_NO] = @CurrencyNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 8
        UPDATE t
           SET t.[INSURED_NAME] = t.[INSURED_NAME]
          FROM dbo.REINSURANCE_CURRENCY AS t
         WHERE t.[CURRENCY_NO] = @CurrencyNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 9
        UPDATE t
           SET t.[PRIORITY] = t.[PRIORITY] + 1
          FROM dbo.REINSURANCE_CURRENCY AS t
         WHERE t.[CURRENCY_NO] = @CurrencyNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 10
        UPDATE t
           SET t.[VOYAGE_REF] = t.[VOYAGE_REF]
          FROM dbo.REINSURANCE_CURRENCY AS t
         WHERE t.[CURRENCY_NO] = @CurrencyNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 11
        UPDATE t
           SET t.[TREATY_REF] = t.[TREATY_REF]
          FROM dbo.REINSURANCE_CURRENCY AS t
         WHERE t.[CURRENCY_NO] = @CurrencyNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 12
        UPDATE t
           SET t.[GROSS_WEIGHT_KG] = t.[GROSS_WEIGHT_KG] * 0.95
          FROM dbo.REINSURANCE_CURRENCY AS t
         WHERE t.[CURRENCY_NO] = @CurrencyNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        INSERT INTO dbo.AUDIT_LOG (TABLE_NAME, KEY_VALUE, USER_ID, LOGGED_AT)
        VALUES (N'REINSURANCE_CURRENCY', @CurrencyNo, @UserId, SYSUTCDATETIME());
        COMMIT TRANSACTION;
    END TRY
    BEGIN CATCH
        IF @@TRANCOUNT > 0 ROLLBACK TRANSACTION;
        THROW;
    END CATCH
END
GO
