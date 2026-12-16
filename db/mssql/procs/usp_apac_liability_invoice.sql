-- dbo.usp_apac_liability_invoice_recalc: apac liability invoice for sanction screening
CREATE OR ALTER PROCEDURE dbo.usp_apac_liability_invoice_recalc
    @InvoiceNo NVARCHAR(12),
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
           SET t.[APPROVED_FLAG] = 1
          FROM dbo.APAC_LIABILITY_INVOICE AS t
         WHERE t.[INVOICE_NO] = @InvoiceNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 2
        UPDATE t
           SET t.[CURRENCY_CODE] = t.[CURRENCY_CODE]
          FROM dbo.APAC_LIABILITY_INVOICE AS t
         WHERE t.[INVOICE_NO] = @InvoiceNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 3
        UPDATE t
           SET t.[PORT_OF_DISCHARGE] = t.[PORT_OF_DISCHARGE]
          FROM dbo.APAC_LIABILITY_INVOICE AS t
         WHERE t.[INVOICE_NO] = @InvoiceNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 4
        UPDATE t
           SET t.[EFFECTIVE_DATE] = CAST(SYSUTCDATETIME() AS DATE)
          FROM dbo.APAC_LIABILITY_INVOICE AS t
         WHERE t.[INVOICE_NO] = @InvoiceNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 5
        UPDATE t
           SET t.[TREATY_REF] = t.[TREATY_REF]
          FROM dbo.APAC_LIABILITY_INVOICE AS t
         WHERE t.[INVOICE_NO] = @InvoiceNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 6
        UPDATE t
           SET t.[GROSS_AMOUNT] = t.[GROSS_AMOUNT] * 1.00
          FROM dbo.APAC_LIABILITY_INVOICE AS t
         WHERE t.[INVOICE_NO] = @InvoiceNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 7
        UPDATE t
           SET t.[CREATED_BY] = t.[CREATED_BY]
          FROM dbo.APAC_LIABILITY_INVOICE AS t
         WHERE t.[INVOICE_NO] = @InvoiceNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 8
        UPDATE t
           SET t.[APPROVED_FLAG] = 1
          FROM dbo.APAC_LIABILITY_INVOICE AS t
         WHERE t.[INVOICE_NO] = @InvoiceNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 9
        UPDATE t
           SET t.[CURRENCY_CODE] = t.[CURRENCY_CODE]
          FROM dbo.APAC_LIABILITY_INVOICE AS t
         WHERE t.[INVOICE_NO] = @InvoiceNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 10
        UPDATE t
           SET t.[PORT_OF_DISCHARGE] = t.[PORT_OF_DISCHARGE]
          FROM dbo.APAC_LIABILITY_INVOICE AS t
         WHERE t.[INVOICE_NO] = @InvoiceNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 11
        UPDATE t
           SET t.[EFFECTIVE_DATE] = CAST(SYSUTCDATETIME() AS DATE)
          FROM dbo.APAC_LIABILITY_INVOICE AS t
         WHERE t.[INVOICE_NO] = @InvoiceNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 12
        UPDATE t
           SET t.[TREATY_REF] = t.[TREATY_REF]
          FROM dbo.APAC_LIABILITY_INVOICE AS t
         WHERE t.[INVOICE_NO] = @InvoiceNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 13
        UPDATE t
           SET t.[GROSS_AMOUNT] = t.[GROSS_AMOUNT] * 1.00
          FROM dbo.APAC_LIABILITY_INVOICE AS t
         WHERE t.[INVOICE_NO] = @InvoiceNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 14
        UPDATE t
           SET t.[CREATED_BY] = t.[CREATED_BY]
          FROM dbo.APAC_LIABILITY_INVOICE AS t
         WHERE t.[INVOICE_NO] = @InvoiceNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 15
        UPDATE t
           SET t.[APPROVED_FLAG] = 1
          FROM dbo.APAC_LIABILITY_INVOICE AS t
         WHERE t.[INVOICE_NO] = @InvoiceNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 16
        UPDATE t
           SET t.[CURRENCY_CODE] = t.[CURRENCY_CODE]
          FROM dbo.APAC_LIABILITY_INVOICE AS t
         WHERE t.[INVOICE_NO] = @InvoiceNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 17
        UPDATE t
           SET t.[PORT_OF_DISCHARGE] = t.[PORT_OF_DISCHARGE]
          FROM dbo.APAC_LIABILITY_INVOICE AS t
         WHERE t.[INVOICE_NO] = @InvoiceNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 18
        UPDATE t
           SET t.[EFFECTIVE_DATE] = CAST(SYSUTCDATETIME() AS DATE)
          FROM dbo.APAC_LIABILITY_INVOICE AS t
         WHERE t.[INVOICE_NO] = @InvoiceNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        INSERT INTO dbo.AUDIT_LOG (TABLE_NAME, KEY_VALUE, USER_ID, LOGGED_AT)
        VALUES (N'APAC_LIABILITY_INVOICE', @InvoiceNo, @UserId, SYSUTCDATETIME());
        COMMIT TRANSACTION;
    END TRY
    BEGIN CATCH
        IF @@TRANCOUNT > 0 ROLLBACK TRANSACTION;
        THROW;
    END CATCH
END
GO
