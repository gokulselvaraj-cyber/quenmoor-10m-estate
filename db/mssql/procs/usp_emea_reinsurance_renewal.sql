-- dbo.usp_emea_reinsurance_renewal_upsert: emea reinsurance renewal for sanction screening
CREATE OR ALTER PROCEDURE dbo.usp_emea_reinsurance_renewal_upsert
    @RenewalNo NVARCHAR(12),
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
          FROM dbo.EMEA_REINSURANCE_RENEWAL AS t
         WHERE t.[RENEWAL_NO] = @RenewalNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 2
        UPDATE t
           SET t.[GROSS_WEIGHT_KG] = t.[GROSS_WEIGHT_KG] * 1.05
          FROM dbo.EMEA_REINSURANCE_RENEWAL AS t
         WHERE t.[RENEWAL_NO] = @RenewalNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 3
        UPDATE t
           SET t.[GROSS_AMOUNT] = t.[GROSS_AMOUNT] * 1.05
          FROM dbo.EMEA_REINSURANCE_RENEWAL AS t
         WHERE t.[RENEWAL_NO] = @RenewalNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 4
        UPDATE t
           SET t.[INSURED_NAME] = t.[INSURED_NAME]
          FROM dbo.EMEA_REINSURANCE_RENEWAL AS t
         WHERE t.[RENEWAL_NO] = @RenewalNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 5
        UPDATE t
           SET t.[VOYAGE_REF] = t.[VOYAGE_REF]
          FROM dbo.EMEA_REINSURANCE_RENEWAL AS t
         WHERE t.[RENEWAL_NO] = @RenewalNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 6
        UPDATE t
           SET t.[SUM_INSURED] = t.[SUM_INSURED] * 1.05
          FROM dbo.EMEA_REINSURANCE_RENEWAL AS t
         WHERE t.[RENEWAL_NO] = @RenewalNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 7
        UPDATE t
           SET t.[SURVEYOR_REF] = t.[SURVEYOR_REF]
          FROM dbo.EMEA_REINSURANCE_RENEWAL AS t
         WHERE t.[RENEWAL_NO] = @RenewalNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 8
        UPDATE t
           SET t.[SETTLEMENT_DATE] = CAST(SYSUTCDATETIME() AS DATE)
          FROM dbo.EMEA_REINSURANCE_RENEWAL AS t
         WHERE t.[RENEWAL_NO] = @RenewalNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 9
        UPDATE t
           SET t.[APPROVED_FLAG] = 1
          FROM dbo.EMEA_REINSURANCE_RENEWAL AS t
         WHERE t.[RENEWAL_NO] = @RenewalNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        INSERT INTO dbo.AUDIT_LOG (TABLE_NAME, KEY_VALUE, USER_ID, LOGGED_AT)
        VALUES (N'EMEA_REINSURANCE_RENEWAL', @RenewalNo, @UserId, SYSUTCDATETIME());
        COMMIT TRANSACTION;
    END TRY
    BEGIN CATCH
        IF @@TRANCOUNT > 0 ROLLBACK TRANSACTION;
        THROW;
    END CATCH
END
GO
