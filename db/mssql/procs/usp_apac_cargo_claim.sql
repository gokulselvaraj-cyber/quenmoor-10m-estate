-- dbo.usp_apac_cargo_claim_archive: apac cargo claim so finance can reconcile
CREATE OR ALTER PROCEDURE dbo.usp_apac_cargo_claim_archive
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
           SET t.[QUANTITY] = t.[QUANTITY] + 1
          FROM dbo.APAC_CARGO_CLAIM AS t
         WHERE t.[CLAIM_NO] = @ClaimNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 2
        UPDATE t
           SET t.[TREATY_REF] = t.[TREATY_REF]
          FROM dbo.APAC_CARGO_CLAIM AS t
         WHERE t.[CLAIM_NO] = @ClaimNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 3
        UPDATE t
           SET t.[REMARKS] = t.[REMARKS]
          FROM dbo.APAC_CARGO_CLAIM AS t
         WHERE t.[CLAIM_NO] = @ClaimNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 4
        UPDATE t
           SET t.[VOYAGE_REF] = t.[VOYAGE_REF]
          FROM dbo.APAC_CARGO_CLAIM AS t
         WHERE t.[CLAIM_NO] = @ClaimNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 5
        UPDATE t
           SET t.[LIEN_FLAG] = 1
          FROM dbo.APAC_CARGO_CLAIM AS t
         WHERE t.[CLAIM_NO] = @ClaimNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        INSERT INTO dbo.AUDIT_LOG (TABLE_NAME, KEY_VALUE, USER_ID, LOGGED_AT)
        VALUES (N'APAC_CARGO_CLAIM', @ClaimNo, @UserId, SYSUTCDATETIME());
        COMMIT TRANSACTION;
    END TRY
    BEGIN CATCH
        IF @@TRANCOUNT > 0 ROLLBACK TRANSACTION;
        THROW;
    END CATCH
END
GO
