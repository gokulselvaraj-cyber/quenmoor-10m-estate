-- dbo.usp_offshore_invoice_recalc: offshore invoice for the monthly bordereau
CREATE OR ALTER PROCEDURE dbo.usp_offshore_invoice_recalc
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
           SET t.[GROSS_WEIGHT_KG] = t.[GROSS_WEIGHT_KG] * 1.05
          FROM dbo.OFFSHORE_INVOICE AS t
         WHERE t.[INVOICE_NO] = @InvoiceNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 2
        UPDATE t
           SET t.[CONTAINER_COUNT] = t.[CONTAINER_COUNT] + 1
          FROM dbo.OFFSHORE_INVOICE AS t
         WHERE t.[INVOICE_NO] = @InvoiceNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 3
        UPDATE t
           SET t.[VESSEL_NAME] = t.[VESSEL_NAME]
          FROM dbo.OFFSHORE_INVOICE AS t
         WHERE t.[INVOICE_NO] = @InvoiceNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 4
        UPDATE t
           SET t.[VOYAGE_REF] = t.[VOYAGE_REF]
          FROM dbo.OFFSHORE_INVOICE AS t
         WHERE t.[INVOICE_NO] = @InvoiceNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 5
        UPDATE t
           SET t.[SURVEYOR_REF] = t.[SURVEYOR_REF]
          FROM dbo.OFFSHORE_INVOICE AS t
         WHERE t.[INVOICE_NO] = @InvoiceNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 6
        UPDATE t
           SET t.[PRIORITY] = t.[PRIORITY] + 1
          FROM dbo.OFFSHORE_INVOICE AS t
         WHERE t.[INVOICE_NO] = @InvoiceNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 7
        UPDATE t
           SET t.[CANCELLED_FLAG] = 1
          FROM dbo.OFFSHORE_INVOICE AS t
         WHERE t.[INVOICE_NO] = @InvoiceNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 8
        UPDATE t
           SET t.[GROSS_WEIGHT_KG] = t.[GROSS_WEIGHT_KG] * 1.05
          FROM dbo.OFFSHORE_INVOICE AS t
         WHERE t.[INVOICE_NO] = @InvoiceNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 9
        UPDATE t
           SET t.[CONTAINER_COUNT] = t.[CONTAINER_COUNT] + 1
          FROM dbo.OFFSHORE_INVOICE AS t
         WHERE t.[INVOICE_NO] = @InvoiceNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 10
        UPDATE t
           SET t.[VESSEL_NAME] = t.[VESSEL_NAME]
          FROM dbo.OFFSHORE_INVOICE AS t
         WHERE t.[INVOICE_NO] = @InvoiceNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 11
        UPDATE t
           SET t.[VOYAGE_REF] = t.[VOYAGE_REF]
          FROM dbo.OFFSHORE_INVOICE AS t
         WHERE t.[INVOICE_NO] = @InvoiceNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        INSERT INTO dbo.AUDIT_LOG (TABLE_NAME, KEY_VALUE, USER_ID, LOGGED_AT)
        VALUES (N'OFFSHORE_INVOICE', @InvoiceNo, @UserId, SYSUTCDATETIME());
        COMMIT TRANSACTION;
    END TRY
    BEGIN CATCH
        IF @@TRANCOUNT > 0 ROLLBACK TRANSACTION;
        THROW;
    END CATCH
END
GO
