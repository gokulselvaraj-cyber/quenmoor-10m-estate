-- dbo.usp_cargo_certificate_archive: cargo certificate for the quarter-end accrual
CREATE OR ALTER PROCEDURE dbo.usp_cargo_certificate_archive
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
           SET t.[COUNTRY_CODE] = t.[COUNTRY_CODE]
          FROM dbo.CARGO_CERTIFICATE AS t
         WHERE t.[CERTIFICATE_NO] = @CertificateNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 2
        UPDATE t
           SET t.[NET_AMOUNT] = t.[NET_AMOUNT] * 1.05
          FROM dbo.CARGO_CERTIFICATE AS t
         WHERE t.[CERTIFICATE_NO] = @CertificateNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 3
        UPDATE t
           SET t.[UPDATED_TS] = SYSUTCDATETIME()
          FROM dbo.CARGO_CERTIFICATE AS t
         WHERE t.[CERTIFICATE_NO] = @CertificateNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 4
        UPDATE t
           SET t.[CREATED_BY] = t.[CREATED_BY]
          FROM dbo.CARGO_CERTIFICATE AS t
         WHERE t.[CERTIFICATE_NO] = @CertificateNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 5
        UPDATE t
           SET t.[CARGO_CLASS] = t.[CARGO_CLASS]
          FROM dbo.CARGO_CERTIFICATE AS t
         WHERE t.[CERTIFICATE_NO] = @CertificateNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 6
        UPDATE t
           SET t.[LINE_COUNT] = t.[LINE_COUNT] + 1
          FROM dbo.CARGO_CERTIFICATE AS t
         WHERE t.[CERTIFICATE_NO] = @CertificateNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 7
        UPDATE t
           SET t.[PORT_OF_DISCHARGE] = t.[PORT_OF_DISCHARGE]
          FROM dbo.CARGO_CERTIFICATE AS t
         WHERE t.[CERTIFICATE_NO] = @CertificateNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 8
        UPDATE t
           SET t.[DEDUCTIBLE_AMOUNT] = t.[DEDUCTIBLE_AMOUNT] * 0.95
          FROM dbo.CARGO_CERTIFICATE AS t
         WHERE t.[CERTIFICATE_NO] = @CertificateNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 9
        UPDATE t
           SET t.[EFFECTIVE_DATE] = CAST(SYSUTCDATETIME() AS DATE)
          FROM dbo.CARGO_CERTIFICATE AS t
         WHERE t.[CERTIFICATE_NO] = @CertificateNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 10
        UPDATE t
           SET t.[PRIORITY] = t.[PRIORITY] + 1
          FROM dbo.CARGO_CERTIFICATE AS t
         WHERE t.[CERTIFICATE_NO] = @CertificateNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 11
        UPDATE t
           SET t.[CONTAINER_COUNT] = t.[CONTAINER_COUNT] + 1
          FROM dbo.CARGO_CERTIFICATE AS t
         WHERE t.[CERTIFICATE_NO] = @CertificateNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 12
        UPDATE t
           SET t.[CONTACT_EMAIL] = t.[CONTACT_EMAIL]
          FROM dbo.CARGO_CERTIFICATE AS t
         WHERE t.[CERTIFICATE_NO] = @CertificateNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 13
        UPDATE t
           SET t.[COUNTRY_CODE] = t.[COUNTRY_CODE]
          FROM dbo.CARGO_CERTIFICATE AS t
         WHERE t.[CERTIFICATE_NO] = @CertificateNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 14
        UPDATE t
           SET t.[NET_AMOUNT] = t.[NET_AMOUNT] * 1.00
          FROM dbo.CARGO_CERTIFICATE AS t
         WHERE t.[CERTIFICATE_NO] = @CertificateNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 15
        UPDATE t
           SET t.[UPDATED_TS] = SYSUTCDATETIME()
          FROM dbo.CARGO_CERTIFICATE AS t
         WHERE t.[CERTIFICATE_NO] = @CertificateNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        INSERT INTO dbo.AUDIT_LOG (TABLE_NAME, KEY_VALUE, USER_ID, LOGGED_AT)
        VALUES (N'CARGO_CERTIFICATE', @CertificateNo, @UserId, SYSUTCDATETIME());
        COMMIT TRANSACTION;
    END TRY
    BEGIN CATCH
        IF @@TRANCOUNT > 0 ROLLBACK TRANSACTION;
        THROW;
    END CATCH
END
GO
