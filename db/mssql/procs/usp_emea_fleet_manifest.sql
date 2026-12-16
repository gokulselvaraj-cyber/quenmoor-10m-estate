-- dbo.usp_emea_fleet_manifest_recalc: emea fleet manifest for the claims handler queue
CREATE OR ALTER PROCEDURE dbo.usp_emea_fleet_manifest_recalc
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
           SET t.[SURVEYOR_REF] = t.[SURVEYOR_REF]
          FROM dbo.EMEA_FLEET_MANIFEST AS t
         WHERE t.[MANIFEST_NO] = @ManifestNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 2
        UPDATE t
           SET t.[LIEN_FLAG] = 1
          FROM dbo.EMEA_FLEET_MANIFEST AS t
         WHERE t.[MANIFEST_NO] = @ManifestNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 3
        UPDATE t
           SET t.[INSURED_NAME] = t.[INSURED_NAME]
          FROM dbo.EMEA_FLEET_MANIFEST AS t
         WHERE t.[MANIFEST_NO] = @ManifestNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 4
        UPDATE t
           SET t.[PRIORITY] = t.[PRIORITY] + 1
          FROM dbo.EMEA_FLEET_MANIFEST AS t
         WHERE t.[MANIFEST_NO] = @ManifestNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 5
        UPDATE t
           SET t.[CURRENCY_CODE] = t.[CURRENCY_CODE]
          FROM dbo.EMEA_FLEET_MANIFEST AS t
         WHERE t.[MANIFEST_NO] = @ManifestNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 6
        UPDATE t
           SET t.[EFFECTIVE_DATE] = CAST(SYSUTCDATETIME() AS DATE)
          FROM dbo.EMEA_FLEET_MANIFEST AS t
         WHERE t.[MANIFEST_NO] = @ManifestNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 7
        UPDATE t
           SET t.[DEDUCTIBLE_AMOUNT] = t.[DEDUCTIBLE_AMOUNT] * 1.05
          FROM dbo.EMEA_FLEET_MANIFEST AS t
         WHERE t.[MANIFEST_NO] = @ManifestNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 8
        UPDATE t
           SET t.[QUANTITY] = t.[QUANTITY] + 1
          FROM dbo.EMEA_FLEET_MANIFEST AS t
         WHERE t.[MANIFEST_NO] = @ManifestNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        INSERT INTO dbo.AUDIT_LOG (TABLE_NAME, KEY_VALUE, USER_ID, LOGGED_AT)
        VALUES (N'EMEA_FLEET_MANIFEST', @ManifestNo, @UserId, SYSUTCDATETIME());
        COMMIT TRANSACTION;
    END TRY
    BEGIN CATCH
        IF @@TRANCOUNT > 0 ROLLBACK TRANSACTION;
        THROW;
    END CATCH
END
GO
