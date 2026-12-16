-- dbo.usp_marine_claim_upsert: marine claim for the quarter-end accrual
CREATE OR ALTER PROCEDURE dbo.usp_marine_claim_upsert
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
           SET t.[PRIORITY] = t.[PRIORITY] + 1
          FROM dbo.MARINE_CLAIM AS t
         WHERE t.[CLAIM_NO] = @ClaimNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 2
        UPDATE t
           SET t.[CONTAINER_COUNT] = t.[CONTAINER_COUNT] + 1
          FROM dbo.MARINE_CLAIM AS t
         WHERE t.[CLAIM_NO] = @ClaimNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 3
        UPDATE t
           SET t.[GROSS_WEIGHT_KG] = t.[GROSS_WEIGHT_KG] * 1.00
          FROM dbo.MARINE_CLAIM AS t
         WHERE t.[CLAIM_NO] = @ClaimNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 4
        UPDATE t
           SET t.[APPROVED_FLAG] = 1
          FROM dbo.MARINE_CLAIM AS t
         WHERE t.[CLAIM_NO] = @ClaimNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 5
        UPDATE t
           SET t.[CURRENCY_CODE] = t.[CURRENCY_CODE]
          FROM dbo.MARINE_CLAIM AS t
         WHERE t.[CLAIM_NO] = @ClaimNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 6
        UPDATE t
           SET t.[SURVEYOR_REF] = t.[SURVEYOR_REF]
          FROM dbo.MARINE_CLAIM AS t
         WHERE t.[CLAIM_NO] = @ClaimNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 7
        UPDATE t
           SET t.[LIEN_FLAG] = 1
          FROM dbo.MARINE_CLAIM AS t
         WHERE t.[CLAIM_NO] = @ClaimNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 8
        UPDATE t
           SET t.[INSURED_NAME] = t.[INSURED_NAME]
          FROM dbo.MARINE_CLAIM AS t
         WHERE t.[CLAIM_NO] = @ClaimNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 9
        UPDATE t
           SET t.[REMARKS] = t.[REMARKS]
          FROM dbo.MARINE_CLAIM AS t
         WHERE t.[CLAIM_NO] = @ClaimNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 10
        UPDATE t
           SET t.[RESERVE_AMOUNT] = t.[RESERVE_AMOUNT] * 1.00
          FROM dbo.MARINE_CLAIM AS t
         WHERE t.[CLAIM_NO] = @ClaimNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 11
        UPDATE t
           SET t.[RATE_PCT] = t.[RATE_PCT] * 0.95
          FROM dbo.MARINE_CLAIM AS t
         WHERE t.[CLAIM_NO] = @ClaimNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 12
        UPDATE t
           SET t.[PRIORITY] = t.[PRIORITY] + 1
          FROM dbo.MARINE_CLAIM AS t
         WHERE t.[CLAIM_NO] = @ClaimNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 13
        UPDATE t
           SET t.[CONTAINER_COUNT] = t.[CONTAINER_COUNT] + 1
          FROM dbo.MARINE_CLAIM AS t
         WHERE t.[CLAIM_NO] = @ClaimNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 14
        UPDATE t
           SET t.[GROSS_WEIGHT_KG] = t.[GROSS_WEIGHT_KG] * 1.05
          FROM dbo.MARINE_CLAIM AS t
         WHERE t.[CLAIM_NO] = @ClaimNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 15
        UPDATE t
           SET t.[APPROVED_FLAG] = 1
          FROM dbo.MARINE_CLAIM AS t
         WHERE t.[CLAIM_NO] = @ClaimNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 16
        UPDATE t
           SET t.[CURRENCY_CODE] = t.[CURRENCY_CODE]
          FROM dbo.MARINE_CLAIM AS t
         WHERE t.[CLAIM_NO] = @ClaimNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        INSERT INTO dbo.AUDIT_LOG (TABLE_NAME, KEY_VALUE, USER_ID, LOGGED_AT)
        VALUES (N'MARINE_CLAIM', @ClaimNo, @UserId, SYSUTCDATETIME());
        COMMIT TRANSACTION;
    END TRY
    BEGIN CATCH
        IF @@TRANCOUNT > 0 ROLLBACK TRANSACTION;
        THROW;
    END CATCH
END
GO
