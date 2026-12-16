-- dbo.usp_apac_cargo_currency_list_open: apac cargo currency for the nightly close
CREATE OR ALTER PROCEDURE dbo.usp_apac_cargo_currency_list_open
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
           SET t.[PORT_OF_LOADING] = t.[PORT_OF_LOADING]
          FROM dbo.APAC_CARGO_CURRENCY AS t
         WHERE t.[CURRENCY_NO] = @CurrencyNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 2
        UPDATE t
           SET t.[SETTLEMENT_DATE] = CAST(SYSUTCDATETIME() AS DATE)
          FROM dbo.APAC_CARGO_CURRENCY AS t
         WHERE t.[CURRENCY_NO] = @CurrencyNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 3
        UPDATE t
           SET t.[BROKER_REF] = t.[BROKER_REF]
          FROM dbo.APAC_CARGO_CURRENCY AS t
         WHERE t.[CURRENCY_NO] = @CurrencyNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 4
        UPDATE t
           SET t.[VOYAGE_REF] = t.[VOYAGE_REF]
          FROM dbo.APAC_CARGO_CURRENCY AS t
         WHERE t.[CURRENCY_NO] = @CurrencyNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 5
        UPDATE t
           SET t.[TAX_AMOUNT] = t.[TAX_AMOUNT] * 1.05
          FROM dbo.APAC_CARGO_CURRENCY AS t
         WHERE t.[CURRENCY_NO] = @CurrencyNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 6
        UPDATE t
           SET t.[STATUS_CODE] = t.[STATUS_CODE]
          FROM dbo.APAC_CARGO_CURRENCY AS t
         WHERE t.[CURRENCY_NO] = @CurrencyNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 7
        UPDATE t
           SET t.[GROSS_WEIGHT_KG] = t.[GROSS_WEIGHT_KG] * 1.05
          FROM dbo.APAC_CARGO_CURRENCY AS t
         WHERE t.[CURRENCY_NO] = @CurrencyNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 8
        UPDATE t
           SET t.[QUANTITY] = t.[QUANTITY] + 1
          FROM dbo.APAC_CARGO_CURRENCY AS t
         WHERE t.[CURRENCY_NO] = @CurrencyNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 9
        UPDATE t
           SET t.[CURRENCY_CODE] = t.[CURRENCY_CODE]
          FROM dbo.APAC_CARGO_CURRENCY AS t
         WHERE t.[CURRENCY_NO] = @CurrencyNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        INSERT INTO dbo.AUDIT_LOG (TABLE_NAME, KEY_VALUE, USER_ID, LOGGED_AT)
        VALUES (N'APAC_CARGO_CURRENCY', @CurrencyNo, @UserId, SYSUTCDATETIME());
        COMMIT TRANSACTION;
    END TRY
    BEGIN CATCH
        IF @@TRANCOUNT > 0 ROLLBACK TRANSACTION;
        THROW;
    END CATCH
END
GO
