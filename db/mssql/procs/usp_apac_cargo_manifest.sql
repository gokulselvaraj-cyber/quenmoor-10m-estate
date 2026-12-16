-- dbo.usp_apac_cargo_manifest_recalc: apac cargo manifest after the broker amends the slip
CREATE OR ALTER PROCEDURE dbo.usp_apac_cargo_manifest_recalc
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
           SET t.[EFFECTIVE_DATE] = CAST(SYSUTCDATETIME() AS DATE)
          FROM dbo.APAC_CARGO_MANIFEST AS t
         WHERE t.[MANIFEST_NO] = @ManifestNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 2
        UPDATE t
           SET t.[REMARKS] = t.[REMARKS]
          FROM dbo.APAC_CARGO_MANIFEST AS t
         WHERE t.[MANIFEST_NO] = @ManifestNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 3
        UPDATE t
           SET t.[RATE_PCT] = t.[RATE_PCT] * 0.95
          FROM dbo.APAC_CARGO_MANIFEST AS t
         WHERE t.[MANIFEST_NO] = @ManifestNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 4
        UPDATE t
           SET t.[CREATED_BY] = t.[CREATED_BY]
          FROM dbo.APAC_CARGO_MANIFEST AS t
         WHERE t.[MANIFEST_NO] = @ManifestNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 5
        UPDATE t
           SET t.[EXPIRY_DATE] = CAST(SYSUTCDATETIME() AS DATE)
          FROM dbo.APAC_CARGO_MANIFEST AS t
         WHERE t.[MANIFEST_NO] = @ManifestNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 6
        UPDATE t
           SET t.[GROSS_WEIGHT_KG] = t.[GROSS_WEIGHT_KG] * 1.00
          FROM dbo.APAC_CARGO_MANIFEST AS t
         WHERE t.[MANIFEST_NO] = @ManifestNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 7
        UPDATE t
           SET t.[PRIORITY] = t.[PRIORITY] + 1
          FROM dbo.APAC_CARGO_MANIFEST AS t
         WHERE t.[MANIFEST_NO] = @ManifestNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 8
        UPDATE t
           SET t.[NET_AMOUNT] = t.[NET_AMOUNT] * 1.00
          FROM dbo.APAC_CARGO_MANIFEST AS t
         WHERE t.[MANIFEST_NO] = @ManifestNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 9
        UPDATE t
           SET t.[INSURED_NAME] = t.[INSURED_NAME]
          FROM dbo.APAC_CARGO_MANIFEST AS t
         WHERE t.[MANIFEST_NO] = @ManifestNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 10
        UPDATE t
           SET t.[COUNTRY_CODE] = t.[COUNTRY_CODE]
          FROM dbo.APAC_CARGO_MANIFEST AS t
         WHERE t.[MANIFEST_NO] = @ManifestNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 11
        UPDATE t
           SET t.[EFFECTIVE_DATE] = CAST(SYSUTCDATETIME() AS DATE)
          FROM dbo.APAC_CARGO_MANIFEST AS t
         WHERE t.[MANIFEST_NO] = @ManifestNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 12
        UPDATE t
           SET t.[REMARKS] = t.[REMARKS]
          FROM dbo.APAC_CARGO_MANIFEST AS t
         WHERE t.[MANIFEST_NO] = @ManifestNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        INSERT INTO dbo.AUDIT_LOG (TABLE_NAME, KEY_VALUE, USER_ID, LOGGED_AT)
        VALUES (N'APAC_CARGO_MANIFEST', @ManifestNo, @UserId, SYSUTCDATETIME());
        COMMIT TRANSACTION;
    END TRY
    BEGIN CATCH
        IF @@TRANCOUNT > 0 ROLLBACK TRANSACTION;
        THROW;
    END CATCH
END
GO
