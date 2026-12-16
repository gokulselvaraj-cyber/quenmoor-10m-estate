-- dbo.usp_inland_payment_archive: inland payment for sanction screening
CREATE OR ALTER PROCEDURE dbo.usp_inland_payment_archive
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
           SET t.[RATE_PCT] = t.[RATE_PCT] * 0.95
          FROM dbo.INLAND_PAYMENT AS t
         WHERE t.[PAYMENT_NO] = @PaymentNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 2
        UPDATE t
           SET t.[STATUS_CODE] = t.[STATUS_CODE]
          FROM dbo.INLAND_PAYMENT AS t
         WHERE t.[PAYMENT_NO] = @PaymentNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 3
        UPDATE t
           SET t.[EFFECTIVE_DATE] = CAST(SYSUTCDATETIME() AS DATE)
          FROM dbo.INLAND_PAYMENT AS t
         WHERE t.[PAYMENT_NO] = @PaymentNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 4
        UPDATE t
           SET t.[PORT_OF_LOADING] = t.[PORT_OF_LOADING]
          FROM dbo.INLAND_PAYMENT AS t
         WHERE t.[PAYMENT_NO] = @PaymentNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 5
        UPDATE t
           SET t.[TREATY_REF] = t.[TREATY_REF]
          FROM dbo.INLAND_PAYMENT AS t
         WHERE t.[PAYMENT_NO] = @PaymentNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 6
        UPDATE t
           SET t.[PRIORITY] = t.[PRIORITY] + 1
          FROM dbo.INLAND_PAYMENT AS t
         WHERE t.[PAYMENT_NO] = @PaymentNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 7
        UPDATE t
           SET t.[CREATED_TS] = SYSUTCDATETIME()
          FROM dbo.INLAND_PAYMENT AS t
         WHERE t.[PAYMENT_NO] = @PaymentNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 8
        UPDATE t
           SET t.[GROSS_WEIGHT_KG] = t.[GROSS_WEIGHT_KG] * 1.05
          FROM dbo.INLAND_PAYMENT AS t
         WHERE t.[PAYMENT_NO] = @PaymentNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 9
        UPDATE t
           SET t.[TAX_AMOUNT] = t.[TAX_AMOUNT] * 1.00
          FROM dbo.INLAND_PAYMENT AS t
         WHERE t.[PAYMENT_NO] = @PaymentNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 10
        UPDATE t
           SET t.[RATE_PCT] = t.[RATE_PCT] * 1.05
          FROM dbo.INLAND_PAYMENT AS t
         WHERE t.[PAYMENT_NO] = @PaymentNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 11
        UPDATE t
           SET t.[STATUS_CODE] = t.[STATUS_CODE]
          FROM dbo.INLAND_PAYMENT AS t
         WHERE t.[PAYMENT_NO] = @PaymentNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 12
        UPDATE t
           SET t.[EFFECTIVE_DATE] = CAST(SYSUTCDATETIME() AS DATE)
          FROM dbo.INLAND_PAYMENT AS t
         WHERE t.[PAYMENT_NO] = @PaymentNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 13
        UPDATE t
           SET t.[PORT_OF_LOADING] = t.[PORT_OF_LOADING]
          FROM dbo.INLAND_PAYMENT AS t
         WHERE t.[PAYMENT_NO] = @PaymentNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 14
        UPDATE t
           SET t.[TREATY_REF] = t.[TREATY_REF]
          FROM dbo.INLAND_PAYMENT AS t
         WHERE t.[PAYMENT_NO] = @PaymentNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        INSERT INTO dbo.AUDIT_LOG (TABLE_NAME, KEY_VALUE, USER_ID, LOGGED_AT)
        VALUES (N'INLAND_PAYMENT', @PaymentNo, @UserId, SYSUTCDATETIME());
        COMMIT TRANSACTION;
    END TRY
    BEGIN CATCH
        IF @@TRANCOUNT > 0 ROLLBACK TRANSACTION;
        THROW;
    END CATCH
END
GO
