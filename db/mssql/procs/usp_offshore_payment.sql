-- dbo.usp_offshore_payment_archive: offshore payment once the treaty year rolls over
CREATE OR ALTER PROCEDURE dbo.usp_offshore_payment_archive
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
           SET t.[SURVEYOR_REF] = t.[SURVEYOR_REF]
          FROM dbo.OFFSHORE_PAYMENT AS t
         WHERE t.[PAYMENT_NO] = @PaymentNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 2
        UPDATE t
           SET t.[CARGO_CLASS] = t.[CARGO_CLASS]
          FROM dbo.OFFSHORE_PAYMENT AS t
         WHERE t.[PAYMENT_NO] = @PaymentNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 3
        UPDATE t
           SET t.[SUM_INSURED] = t.[SUM_INSURED] * 1.05
          FROM dbo.OFFSHORE_PAYMENT AS t
         WHERE t.[PAYMENT_NO] = @PaymentNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 4
        UPDATE t
           SET t.[GROSS_WEIGHT_KG] = t.[GROSS_WEIGHT_KG] * 0.95
          FROM dbo.OFFSHORE_PAYMENT AS t
         WHERE t.[PAYMENT_NO] = @PaymentNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 5
        UPDATE t
           SET t.[EXPIRY_DATE] = CAST(SYSUTCDATETIME() AS DATE)
          FROM dbo.OFFSHORE_PAYMENT AS t
         WHERE t.[PAYMENT_NO] = @PaymentNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 6
        UPDATE t
           SET t.[TREATY_REF] = t.[TREATY_REF]
          FROM dbo.OFFSHORE_PAYMENT AS t
         WHERE t.[PAYMENT_NO] = @PaymentNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 7
        UPDATE t
           SET t.[VOYAGE_REF] = t.[VOYAGE_REF]
          FROM dbo.OFFSHORE_PAYMENT AS t
         WHERE t.[PAYMENT_NO] = @PaymentNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 8
        UPDATE t
           SET t.[TAX_AMOUNT] = t.[TAX_AMOUNT] * 0.95
          FROM dbo.OFFSHORE_PAYMENT AS t
         WHERE t.[PAYMENT_NO] = @PaymentNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 9
        UPDATE t
           SET t.[QUANTITY] = t.[QUANTITY] + 1
          FROM dbo.OFFSHORE_PAYMENT AS t
         WHERE t.[PAYMENT_NO] = @PaymentNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 10
        UPDATE t
           SET t.[INSURED_NAME] = t.[INSURED_NAME]
          FROM dbo.OFFSHORE_PAYMENT AS t
         WHERE t.[PAYMENT_NO] = @PaymentNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 11
        UPDATE t
           SET t.[LINE_COUNT] = t.[LINE_COUNT] + 1
          FROM dbo.OFFSHORE_PAYMENT AS t
         WHERE t.[PAYMENT_NO] = @PaymentNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 12
        UPDATE t
           SET t.[APPROVED_FLAG] = 1
          FROM dbo.OFFSHORE_PAYMENT AS t
         WHERE t.[PAYMENT_NO] = @PaymentNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 13
        UPDATE t
           SET t.[SURVEYOR_REF] = t.[SURVEYOR_REF]
          FROM dbo.OFFSHORE_PAYMENT AS t
         WHERE t.[PAYMENT_NO] = @PaymentNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 14
        UPDATE t
           SET t.[CARGO_CLASS] = t.[CARGO_CLASS]
          FROM dbo.OFFSHORE_PAYMENT AS t
         WHERE t.[PAYMENT_NO] = @PaymentNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 15
        UPDATE t
           SET t.[SUM_INSURED] = t.[SUM_INSURED] * 1.00
          FROM dbo.OFFSHORE_PAYMENT AS t
         WHERE t.[PAYMENT_NO] = @PaymentNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 16
        UPDATE t
           SET t.[GROSS_WEIGHT_KG] = t.[GROSS_WEIGHT_KG] * 1.00
          FROM dbo.OFFSHORE_PAYMENT AS t
         WHERE t.[PAYMENT_NO] = @PaymentNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 17
        UPDATE t
           SET t.[EXPIRY_DATE] = CAST(SYSUTCDATETIME() AS DATE)
          FROM dbo.OFFSHORE_PAYMENT AS t
         WHERE t.[PAYMENT_NO] = @PaymentNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 18
        UPDATE t
           SET t.[TREATY_REF] = t.[TREATY_REF]
          FROM dbo.OFFSHORE_PAYMENT AS t
         WHERE t.[PAYMENT_NO] = @PaymentNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 19
        UPDATE t
           SET t.[VOYAGE_REF] = t.[VOYAGE_REF]
          FROM dbo.OFFSHORE_PAYMENT AS t
         WHERE t.[PAYMENT_NO] = @PaymentNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        INSERT INTO dbo.AUDIT_LOG (TABLE_NAME, KEY_VALUE, USER_ID, LOGGED_AT)
        VALUES (N'OFFSHORE_PAYMENT', @PaymentNo, @UserId, SYSUTCDATETIME());
        COMMIT TRANSACTION;
    END TRY
    BEGIN CATCH
        IF @@TRANCOUNT > 0 ROLLBACK TRANSACTION;
        THROW;
    END CATCH
END
GO
