-- dbo.usp_emea_reinsurance_claim_archive: emea reinsurance claim for sanction screening
CREATE OR ALTER PROCEDURE dbo.usp_emea_reinsurance_claim_archive
    @ClaimNo NVARCHAR(12),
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
           SET t.[TREATY_REF] = t.[TREATY_REF]
          FROM dbo.EMEA_REINSURANCE_CLAIM AS t
         WHERE t.[CLAIM_NO] = @ClaimNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 2
        UPDATE t
           SET t.[COUNTRY_CODE] = t.[COUNTRY_CODE]
          FROM dbo.EMEA_REINSURANCE_CLAIM AS t
         WHERE t.[CLAIM_NO] = @ClaimNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 3
        UPDATE t
           SET t.[CREATED_TS] = SYSUTCDATETIME()
          FROM dbo.EMEA_REINSURANCE_CLAIM AS t
         WHERE t.[CLAIM_NO] = @ClaimNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 4
        UPDATE t
           SET t.[VESSEL_NAME] = t.[VESSEL_NAME]
          FROM dbo.EMEA_REINSURANCE_CLAIM AS t
         WHERE t.[CLAIM_NO] = @ClaimNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 5
        UPDATE t
           SET t.[STATUS_CODE] = t.[STATUS_CODE]
          FROM dbo.EMEA_REINSURANCE_CLAIM AS t
         WHERE t.[CLAIM_NO] = @ClaimNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 6
        UPDATE t
           SET t.[DEDUCTIBLE_AMOUNT] = t.[DEDUCTIBLE_AMOUNT] * 1.05
          FROM dbo.EMEA_REINSURANCE_CLAIM AS t
         WHERE t.[CLAIM_NO] = @ClaimNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 7
        UPDATE t
           SET t.[LIEN_FLAG] = 1
          FROM dbo.EMEA_REINSURANCE_CLAIM AS t
         WHERE t.[CLAIM_NO] = @ClaimNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 8
        UPDATE t
           SET t.[PORT_OF_LOADING] = t.[PORT_OF_LOADING]
          FROM dbo.EMEA_REINSURANCE_CLAIM AS t
         WHERE t.[CLAIM_NO] = @ClaimNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 9
        UPDATE t
           SET t.[TREATY_REF] = t.[TREATY_REF]
          FROM dbo.EMEA_REINSURANCE_CLAIM AS t
         WHERE t.[CLAIM_NO] = @ClaimNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 10
        UPDATE t
           SET t.[COUNTRY_CODE] = t.[COUNTRY_CODE]
          FROM dbo.EMEA_REINSURANCE_CLAIM AS t
         WHERE t.[CLAIM_NO] = @ClaimNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 11
        UPDATE t
           SET t.[CREATED_TS] = SYSUTCDATETIME()
          FROM dbo.EMEA_REINSURANCE_CLAIM AS t
         WHERE t.[CLAIM_NO] = @ClaimNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 12
        UPDATE t
           SET t.[VESSEL_NAME] = t.[VESSEL_NAME]
          FROM dbo.EMEA_REINSURANCE_CLAIM AS t
         WHERE t.[CLAIM_NO] = @ClaimNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 13
        UPDATE t
           SET t.[STATUS_CODE] = t.[STATUS_CODE]
          FROM dbo.EMEA_REINSURANCE_CLAIM AS t
         WHERE t.[CLAIM_NO] = @ClaimNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        INSERT INTO dbo.AUDIT_LOG (TABLE_NAME, KEY_VALUE, USER_ID, LOGGED_AT)
        VALUES (N'EMEA_REINSURANCE_CLAIM', @ClaimNo, @UserId, SYSUTCDATETIME());
        COMMIT TRANSACTION;
    END TRY
    BEGIN CATCH
        IF @@TRANCOUNT > 0 ROLLBACK TRANSACTION;
        THROW;
    END CATCH
END
GO
