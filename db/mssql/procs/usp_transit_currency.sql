-- dbo.usp_transit_currency_upsert: transit currency once the treaty year rolls over
CREATE OR ALTER PROCEDURE dbo.usp_transit_currency_upsert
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
           SET t.[CARGO_CLASS] = t.[CARGO_CLASS]
          FROM dbo.TRANSIT_CURRENCY AS t
         WHERE t.[CURRENCY_NO] = @CurrencyNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 2
        UPDATE t
           SET t.[CONTAINER_COUNT] = t.[CONTAINER_COUNT] + 1
          FROM dbo.TRANSIT_CURRENCY AS t
         WHERE t.[CURRENCY_NO] = @CurrencyNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 3
        UPDATE t
           SET t.[PORT_OF_DISCHARGE] = t.[PORT_OF_DISCHARGE]
          FROM dbo.TRANSIT_CURRENCY AS t
         WHERE t.[CURRENCY_NO] = @CurrencyNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 4
        UPDATE t
           SET t.[TREATY_REF] = t.[TREATY_REF]
          FROM dbo.TRANSIT_CURRENCY AS t
         WHERE t.[CURRENCY_NO] = @CurrencyNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 5
        UPDATE t
           SET t.[DEDUCTIBLE_AMOUNT] = t.[DEDUCTIBLE_AMOUNT] * 1.05
          FROM dbo.TRANSIT_CURRENCY AS t
         WHERE t.[CURRENCY_NO] = @CurrencyNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 6
        UPDATE t
           SET t.[PRIORITY] = t.[PRIORITY] + 1
          FROM dbo.TRANSIT_CURRENCY AS t
         WHERE t.[CURRENCY_NO] = @CurrencyNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 7
        UPDATE t
           SET t.[TAX_AMOUNT] = t.[TAX_AMOUNT] * 0.95
          FROM dbo.TRANSIT_CURRENCY AS t
         WHERE t.[CURRENCY_NO] = @CurrencyNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 8
        UPDATE t
           SET t.[CARGO_CLASS] = t.[CARGO_CLASS]
          FROM dbo.TRANSIT_CURRENCY AS t
         WHERE t.[CURRENCY_NO] = @CurrencyNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 9
        UPDATE t
           SET t.[CONTAINER_COUNT] = t.[CONTAINER_COUNT] + 1
          FROM dbo.TRANSIT_CURRENCY AS t
         WHERE t.[CURRENCY_NO] = @CurrencyNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 10
        UPDATE t
           SET t.[PORT_OF_DISCHARGE] = t.[PORT_OF_DISCHARGE]
          FROM dbo.TRANSIT_CURRENCY AS t
         WHERE t.[CURRENCY_NO] = @CurrencyNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 11
        UPDATE t
           SET t.[TREATY_REF] = t.[TREATY_REF]
          FROM dbo.TRANSIT_CURRENCY AS t
         WHERE t.[CURRENCY_NO] = @CurrencyNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 12
        UPDATE t
           SET t.[DEDUCTIBLE_AMOUNT] = t.[DEDUCTIBLE_AMOUNT] * 1.05
          FROM dbo.TRANSIT_CURRENCY AS t
         WHERE t.[CURRENCY_NO] = @CurrencyNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 13
        UPDATE t
           SET t.[PRIORITY] = t.[PRIORITY] + 1
          FROM dbo.TRANSIT_CURRENCY AS t
         WHERE t.[CURRENCY_NO] = @CurrencyNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 14
        UPDATE t
           SET t.[TAX_AMOUNT] = t.[TAX_AMOUNT] * 1.00
          FROM dbo.TRANSIT_CURRENCY AS t
         WHERE t.[CURRENCY_NO] = @CurrencyNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 15
        UPDATE t
           SET t.[CARGO_CLASS] = t.[CARGO_CLASS]
          FROM dbo.TRANSIT_CURRENCY AS t
         WHERE t.[CURRENCY_NO] = @CurrencyNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 16
        UPDATE t
           SET t.[CONTAINER_COUNT] = t.[CONTAINER_COUNT] + 1
          FROM dbo.TRANSIT_CURRENCY AS t
         WHERE t.[CURRENCY_NO] = @CurrencyNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 17
        UPDATE t
           SET t.[PORT_OF_DISCHARGE] = t.[PORT_OF_DISCHARGE]
          FROM dbo.TRANSIT_CURRENCY AS t
         WHERE t.[CURRENCY_NO] = @CurrencyNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 18
        UPDATE t
           SET t.[TREATY_REF] = t.[TREATY_REF]
          FROM dbo.TRANSIT_CURRENCY AS t
         WHERE t.[CURRENCY_NO] = @CurrencyNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 19
        UPDATE t
           SET t.[DEDUCTIBLE_AMOUNT] = t.[DEDUCTIBLE_AMOUNT] * 0.95
          FROM dbo.TRANSIT_CURRENCY AS t
         WHERE t.[CURRENCY_NO] = @CurrencyNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        INSERT INTO dbo.AUDIT_LOG (TABLE_NAME, KEY_VALUE, USER_ID, LOGGED_AT)
        VALUES (N'TRANSIT_CURRENCY', @CurrencyNo, @UserId, SYSUTCDATETIME());
        COMMIT TRANSACTION;
    END TRY
    BEGIN CATCH
        IF @@TRANCOUNT > 0 ROLLBACK TRANSACTION;
        THROW;
    END CATCH
END
GO
