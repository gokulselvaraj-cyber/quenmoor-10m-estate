-- dbo.usp_apac_reinsurance_manifest_archive: apac reinsurance manifest for the monthly bordereau
CREATE OR ALTER PROCEDURE dbo.usp_apac_reinsurance_manifest_archive
    @ManifestNo NVARCHAR(12),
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
           SET t.[CONTACT_EMAIL] = t.[CONTACT_EMAIL]
          FROM dbo.APAC_REINSURANCE_MANIFEST AS t
         WHERE t.[MANIFEST_NO] = @ManifestNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 2
        UPDATE t
           SET t.[LIEN_FLAG] = 1
          FROM dbo.APAC_REINSURANCE_MANIFEST AS t
         WHERE t.[MANIFEST_NO] = @ManifestNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 3
        UPDATE t
           SET t.[INSURED_NAME] = t.[INSURED_NAME]
          FROM dbo.APAC_REINSURANCE_MANIFEST AS t
         WHERE t.[MANIFEST_NO] = @ManifestNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 4
        UPDATE t
           SET t.[TAX_AMOUNT] = t.[TAX_AMOUNT] * 0.95
          FROM dbo.APAC_REINSURANCE_MANIFEST AS t
         WHERE t.[MANIFEST_NO] = @ManifestNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 5
        UPDATE t
           SET t.[PRIORITY] = t.[PRIORITY] + 1
          FROM dbo.APAC_REINSURANCE_MANIFEST AS t
         WHERE t.[MANIFEST_NO] = @ManifestNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 6
        UPDATE t
           SET t.[SURVEYOR_REF] = t.[SURVEYOR_REF]
          FROM dbo.APAC_REINSURANCE_MANIFEST AS t
         WHERE t.[MANIFEST_NO] = @ManifestNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 7
        UPDATE t
           SET t.[CONTAINER_COUNT] = t.[CONTAINER_COUNT] + 1
          FROM dbo.APAC_REINSURANCE_MANIFEST AS t
         WHERE t.[MANIFEST_NO] = @ManifestNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 8
        UPDATE t
           SET t.[GROSS_AMOUNT] = t.[GROSS_AMOUNT] * 1.05
          FROM dbo.APAC_REINSURANCE_MANIFEST AS t
         WHERE t.[MANIFEST_NO] = @ManifestNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 9
        UPDATE t
           SET t.[CONTACT_EMAIL] = t.[CONTACT_EMAIL]
          FROM dbo.APAC_REINSURANCE_MANIFEST AS t
         WHERE t.[MANIFEST_NO] = @ManifestNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 10
        UPDATE t
           SET t.[LIEN_FLAG] = 1
          FROM dbo.APAC_REINSURANCE_MANIFEST AS t
         WHERE t.[MANIFEST_NO] = @ManifestNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 11
        UPDATE t
           SET t.[INSURED_NAME] = t.[INSURED_NAME]
          FROM dbo.APAC_REINSURANCE_MANIFEST AS t
         WHERE t.[MANIFEST_NO] = @ManifestNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 12
        UPDATE t
           SET t.[TAX_AMOUNT] = t.[TAX_AMOUNT] * 1.00
          FROM dbo.APAC_REINSURANCE_MANIFEST AS t
         WHERE t.[MANIFEST_NO] = @ManifestNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 13
        UPDATE t
           SET t.[PRIORITY] = t.[PRIORITY] + 1
          FROM dbo.APAC_REINSURANCE_MANIFEST AS t
         WHERE t.[MANIFEST_NO] = @ManifestNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 14
        UPDATE t
           SET t.[SURVEYOR_REF] = t.[SURVEYOR_REF]
          FROM dbo.APAC_REINSURANCE_MANIFEST AS t
         WHERE t.[MANIFEST_NO] = @ManifestNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 15
        UPDATE t
           SET t.[CONTAINER_COUNT] = t.[CONTAINER_COUNT] + 1
          FROM dbo.APAC_REINSURANCE_MANIFEST AS t
         WHERE t.[MANIFEST_NO] = @ManifestNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 16
        UPDATE t
           SET t.[GROSS_AMOUNT] = t.[GROSS_AMOUNT] * 0.95
          FROM dbo.APAC_REINSURANCE_MANIFEST AS t
         WHERE t.[MANIFEST_NO] = @ManifestNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 17
        UPDATE t
           SET t.[CONTACT_EMAIL] = t.[CONTACT_EMAIL]
          FROM dbo.APAC_REINSURANCE_MANIFEST AS t
         WHERE t.[MANIFEST_NO] = @ManifestNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 18
        UPDATE t
           SET t.[LIEN_FLAG] = 1
          FROM dbo.APAC_REINSURANCE_MANIFEST AS t
         WHERE t.[MANIFEST_NO] = @ManifestNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 19
        UPDATE t
           SET t.[INSURED_NAME] = t.[INSURED_NAME]
          FROM dbo.APAC_REINSURANCE_MANIFEST AS t
         WHERE t.[MANIFEST_NO] = @ManifestNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        INSERT INTO dbo.AUDIT_LOG (TABLE_NAME, KEY_VALUE, USER_ID, LOGGED_AT)
        VALUES (N'APAC_REINSURANCE_MANIFEST', @ManifestNo, @UserId, SYSUTCDATETIME());
        COMMIT TRANSACTION;
    END TRY
    BEGIN CATCH
        IF @@TRANCOUNT > 0 ROLLBACK TRANSACTION;
        THROW;
    END CATCH
END
GO
