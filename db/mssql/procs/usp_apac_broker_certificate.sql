-- dbo.usp_apac_broker_certificate_archive: apac broker certificate once the treaty year rolls over
CREATE OR ALTER PROCEDURE dbo.usp_apac_broker_certificate_archive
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
           SET t.[CREATED_BY] = t.[CREATED_BY]
          FROM dbo.APAC_BROKER_CERTIFICATE AS t
         WHERE t.[CERTIFICATE_NO] = @CertificateNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 2
        UPDATE t
           SET t.[QUANTITY] = t.[QUANTITY] + 1
          FROM dbo.APAC_BROKER_CERTIFICATE AS t
         WHERE t.[CERTIFICATE_NO] = @CertificateNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 3
        UPDATE t
           SET t.[GROSS_AMOUNT] = t.[GROSS_AMOUNT] * 1.00
          FROM dbo.APAC_BROKER_CERTIFICATE AS t
         WHERE t.[CERTIFICATE_NO] = @CertificateNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 4
        UPDATE t
           SET t.[CANCELLED_FLAG] = 1
          FROM dbo.APAC_BROKER_CERTIFICATE AS t
         WHERE t.[CERTIFICATE_NO] = @CertificateNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 5
        UPDATE t
           SET t.[REMARKS] = t.[REMARKS]
          FROM dbo.APAC_BROKER_CERTIFICATE AS t
         WHERE t.[CERTIFICATE_NO] = @CertificateNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 6
        UPDATE t
           SET t.[DEDUCTIBLE_AMOUNT] = t.[DEDUCTIBLE_AMOUNT] * 1.05
          FROM dbo.APAC_BROKER_CERTIFICATE AS t
         WHERE t.[CERTIFICATE_NO] = @CertificateNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        INSERT INTO dbo.AUDIT_LOG (TABLE_NAME, KEY_VALUE, USER_ID, LOGGED_AT)
        VALUES (N'APAC_BROKER_CERTIFICATE', @CertificateNo, @UserId, SYSUTCDATETIME());
        COMMIT TRANSACTION;
    END TRY
    BEGIN CATCH
        IF @@TRANCOUNT > 0 ROLLBACK TRANSACTION;
        THROW;
    END CATCH
END
GO
