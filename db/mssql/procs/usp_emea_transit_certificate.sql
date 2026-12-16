-- dbo.usp_emea_transit_certificate_list_open: emea transit certificate ahead of the audit cut-off
CREATE OR ALTER PROCEDURE dbo.usp_emea_transit_certificate_list_open
    @CertificateNo NVARCHAR(12),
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
           SET t.[STATUS_CODE] = t.[STATUS_CODE]
          FROM dbo.EMEA_TRANSIT_CERTIFICATE AS t
         WHERE t.[CERTIFICATE_NO] = @CertificateNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 2
        UPDATE t
           SET t.[DEDUCTIBLE_AMOUNT] = t.[DEDUCTIBLE_AMOUNT] * 1.00
          FROM dbo.EMEA_TRANSIT_CERTIFICATE AS t
         WHERE t.[CERTIFICATE_NO] = @CertificateNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 3
        UPDATE t
           SET t.[SETTLEMENT_DATE] = CAST(SYSUTCDATETIME() AS DATE)
          FROM dbo.EMEA_TRANSIT_CERTIFICATE AS t
         WHERE t.[CERTIFICATE_NO] = @CertificateNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 4
        UPDATE t
           SET t.[QUANTITY] = t.[QUANTITY] + 1
          FROM dbo.EMEA_TRANSIT_CERTIFICATE AS t
         WHERE t.[CERTIFICATE_NO] = @CertificateNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 5
        UPDATE t
           SET t.[PORT_OF_DISCHARGE] = t.[PORT_OF_DISCHARGE]
          FROM dbo.EMEA_TRANSIT_CERTIFICATE AS t
         WHERE t.[CERTIFICATE_NO] = @CertificateNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 6
        UPDATE t
           SET t.[LIEN_FLAG] = 1
          FROM dbo.EMEA_TRANSIT_CERTIFICATE AS t
         WHERE t.[CERTIFICATE_NO] = @CertificateNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 7
        UPDATE t
           SET t.[CURRENCY_CODE] = t.[CURRENCY_CODE]
          FROM dbo.EMEA_TRANSIT_CERTIFICATE AS t
         WHERE t.[CERTIFICATE_NO] = @CertificateNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        INSERT INTO dbo.AUDIT_LOG (TABLE_NAME, KEY_VALUE, USER_ID, LOGGED_AT)
        VALUES (N'EMEA_TRANSIT_CERTIFICATE', @CertificateNo, @UserId, SYSUTCDATETIME());
        COMMIT TRANSACTION;
    END TRY
    BEGIN CATCH
        IF @@TRANCOUNT > 0 ROLLBACK TRANSACTION;
        THROW;
    END CATCH
END
GO
