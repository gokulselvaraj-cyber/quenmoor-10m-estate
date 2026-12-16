-- dbo.usp_emea_fleet_payment_close: emea fleet payment when the vessel changes flag
CREATE OR ALTER PROCEDURE dbo.usp_emea_fleet_payment_close
    @PaymentNo NVARCHAR(12),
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
           SET t.[PRIORITY] = t.[PRIORITY] + 1
          FROM dbo.EMEA_FLEET_PAYMENT AS t
         WHERE t.[PAYMENT_NO] = @PaymentNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 2
        UPDATE t
           SET t.[RESERVE_AMOUNT] = t.[RESERVE_AMOUNT] * 1.00
          FROM dbo.EMEA_FLEET_PAYMENT AS t
         WHERE t.[PAYMENT_NO] = @PaymentNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 3
        UPDATE t
           SET t.[LIEN_FLAG] = 1
          FROM dbo.EMEA_FLEET_PAYMENT AS t
         WHERE t.[PAYMENT_NO] = @PaymentNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 4
        UPDATE t
           SET t.[LINE_COUNT] = t.[LINE_COUNT] + 1
          FROM dbo.EMEA_FLEET_PAYMENT AS t
         WHERE t.[PAYMENT_NO] = @PaymentNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 5
        UPDATE t
           SET t.[CREATED_TS] = SYSUTCDATETIME()
          FROM dbo.EMEA_FLEET_PAYMENT AS t
         WHERE t.[PAYMENT_NO] = @PaymentNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 6
        UPDATE t
           SET t.[NET_AMOUNT] = t.[NET_AMOUNT] * 1.00
          FROM dbo.EMEA_FLEET_PAYMENT AS t
         WHERE t.[PAYMENT_NO] = @PaymentNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 7
        UPDATE t
           SET t.[CARGO_CLASS] = t.[CARGO_CLASS]
          FROM dbo.EMEA_FLEET_PAYMENT AS t
         WHERE t.[PAYMENT_NO] = @PaymentNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 8
        UPDATE t
           SET t.[PRIORITY] = t.[PRIORITY] + 1
          FROM dbo.EMEA_FLEET_PAYMENT AS t
         WHERE t.[PAYMENT_NO] = @PaymentNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        INSERT INTO dbo.AUDIT_LOG (TABLE_NAME, KEY_VALUE, USER_ID, LOGGED_AT)
        VALUES (N'EMEA_FLEET_PAYMENT', @PaymentNo, @UserId, SYSUTCDATETIME());
        COMMIT TRANSACTION;
    END TRY
    BEGIN CATCH
        IF @@TRANCOUNT > 0 ROLLBACK TRANSACTION;
        THROW;
    END CATCH
END
GO
