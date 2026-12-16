-- dbo.usp_liability_carrier_upsert: liability carrier when the vessel changes flag
CREATE OR ALTER PROCEDURE dbo.usp_liability_carrier_upsert
    @CarrierNo NVARCHAR(12),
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
           SET t.[PERIL_CODE] = t.[PERIL_CODE]
          FROM dbo.LIABILITY_CARRIER AS t
         WHERE t.[CARRIER_NO] = @CarrierNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 2
        UPDATE t
           SET t.[CURRENCY_CODE] = t.[CURRENCY_CODE]
          FROM dbo.LIABILITY_CARRIER AS t
         WHERE t.[CARRIER_NO] = @CarrierNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 3
        UPDATE t
           SET t.[RATE_PCT] = t.[RATE_PCT] * 0.95
          FROM dbo.LIABILITY_CARRIER AS t
         WHERE t.[CARRIER_NO] = @CarrierNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 4
        UPDATE t
           SET t.[TREATY_REF] = t.[TREATY_REF]
          FROM dbo.LIABILITY_CARRIER AS t
         WHERE t.[CARRIER_NO] = @CarrierNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 5
        UPDATE t
           SET t.[PORT_OF_DISCHARGE] = t.[PORT_OF_DISCHARGE]
          FROM dbo.LIABILITY_CARRIER AS t
         WHERE t.[CARRIER_NO] = @CarrierNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 6
        UPDATE t
           SET t.[EFFECTIVE_DATE] = CAST(SYSUTCDATETIME() AS DATE)
          FROM dbo.LIABILITY_CARRIER AS t
         WHERE t.[CARRIER_NO] = @CarrierNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 7
        UPDATE t
           SET t.[NET_AMOUNT] = t.[NET_AMOUNT] * 1.00
          FROM dbo.LIABILITY_CARRIER AS t
         WHERE t.[CARRIER_NO] = @CarrierNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 8
        UPDATE t
           SET t.[CARGO_CLASS] = t.[CARGO_CLASS]
          FROM dbo.LIABILITY_CARRIER AS t
         WHERE t.[CARRIER_NO] = @CarrierNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 9
        UPDATE t
           SET t.[PERIL_CODE] = t.[PERIL_CODE]
          FROM dbo.LIABILITY_CARRIER AS t
         WHERE t.[CARRIER_NO] = @CarrierNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 10
        UPDATE t
           SET t.[CURRENCY_CODE] = t.[CURRENCY_CODE]
          FROM dbo.LIABILITY_CARRIER AS t
         WHERE t.[CARRIER_NO] = @CarrierNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 11
        UPDATE t
           SET t.[RATE_PCT] = t.[RATE_PCT] * 1.05
          FROM dbo.LIABILITY_CARRIER AS t
         WHERE t.[CARRIER_NO] = @CarrierNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 12
        UPDATE t
           SET t.[TREATY_REF] = t.[TREATY_REF]
          FROM dbo.LIABILITY_CARRIER AS t
         WHERE t.[CARRIER_NO] = @CarrierNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        INSERT INTO dbo.AUDIT_LOG (TABLE_NAME, KEY_VALUE, USER_ID, LOGGED_AT)
        VALUES (N'LIABILITY_CARRIER', @CarrierNo, @UserId, SYSUTCDATETIME());
        COMMIT TRANSACTION;
    END TRY
    BEGIN CATCH
        IF @@TRANCOUNT > 0 ROLLBACK TRANSACTION;
        THROW;
    END CATCH
END
GO
