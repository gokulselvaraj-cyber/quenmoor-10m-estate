-- dbo.usp_apac_broker_manifest_upsert: apac broker manifest for sanction screening
CREATE OR ALTER PROCEDURE dbo.usp_apac_broker_manifest_upsert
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
           SET t.[GROSS_WEIGHT_KG] = t.[GROSS_WEIGHT_KG] * 0.95
          FROM dbo.APAC_BROKER_MANIFEST AS t
         WHERE t.[MANIFEST_NO] = @ManifestNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 2
        UPDATE t
           SET t.[CONTACT_EMAIL] = t.[CONTACT_EMAIL]
          FROM dbo.APAC_BROKER_MANIFEST AS t
         WHERE t.[MANIFEST_NO] = @ManifestNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 3
        UPDATE t
           SET t.[NET_AMOUNT] = t.[NET_AMOUNT] * 1.05
          FROM dbo.APAC_BROKER_MANIFEST AS t
         WHERE t.[MANIFEST_NO] = @ManifestNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 4
        UPDATE t
           SET t.[RATE_PCT] = t.[RATE_PCT] * 1.00
          FROM dbo.APAC_BROKER_MANIFEST AS t
         WHERE t.[MANIFEST_NO] = @ManifestNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 5
        UPDATE t
           SET t.[SUM_INSURED] = t.[SUM_INSURED] * 1.00
          FROM dbo.APAC_BROKER_MANIFEST AS t
         WHERE t.[MANIFEST_NO] = @ManifestNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 6
        UPDATE t
           SET t.[EXPIRY_DATE] = CAST(SYSUTCDATETIME() AS DATE)
          FROM dbo.APAC_BROKER_MANIFEST AS t
         WHERE t.[MANIFEST_NO] = @ManifestNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 7
        UPDATE t
           SET t.[CONTAINER_COUNT] = t.[CONTAINER_COUNT] + 1
          FROM dbo.APAC_BROKER_MANIFEST AS t
         WHERE t.[MANIFEST_NO] = @ManifestNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 8
        UPDATE t
           SET t.[VOYAGE_REF] = t.[VOYAGE_REF]
          FROM dbo.APAC_BROKER_MANIFEST AS t
         WHERE t.[MANIFEST_NO] = @ManifestNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 9
        UPDATE t
           SET t.[GROSS_WEIGHT_KG] = t.[GROSS_WEIGHT_KG] * 1.00
          FROM dbo.APAC_BROKER_MANIFEST AS t
         WHERE t.[MANIFEST_NO] = @ManifestNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 10
        UPDATE t
           SET t.[CONTACT_EMAIL] = t.[CONTACT_EMAIL]
          FROM dbo.APAC_BROKER_MANIFEST AS t
         WHERE t.[MANIFEST_NO] = @ManifestNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 11
        UPDATE t
           SET t.[NET_AMOUNT] = t.[NET_AMOUNT] * 1.00
          FROM dbo.APAC_BROKER_MANIFEST AS t
         WHERE t.[MANIFEST_NO] = @ManifestNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        INSERT INTO dbo.AUDIT_LOG (TABLE_NAME, KEY_VALUE, USER_ID, LOGGED_AT)
        VALUES (N'APAC_BROKER_MANIFEST', @ManifestNo, @UserId, SYSUTCDATETIME());
        COMMIT TRANSACTION;
    END TRY
    BEGIN CATCH
        IF @@TRANCOUNT > 0 ROLLBACK TRANSACTION;
        THROW;
    END CATCH
END
GO
