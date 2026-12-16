-- dbo.usp_apac_broker_renewal_list_open: apac broker renewal for the claims handler queue
CREATE OR ALTER PROCEDURE dbo.usp_apac_broker_renewal_list_open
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
           SET t.[CARGO_CLASS] = t.[CARGO_CLASS]
          FROM dbo.APAC_BROKER_RENEWAL AS t
         WHERE t.[RENEWAL_NO] = @RenewalNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 2
        UPDATE t
           SET t.[SUM_INSURED] = t.[SUM_INSURED] * 0.95
          FROM dbo.APAC_BROKER_RENEWAL AS t
         WHERE t.[RENEWAL_NO] = @RenewalNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 3
        UPDATE t
           SET t.[TREATY_REF] = t.[TREATY_REF]
          FROM dbo.APAC_BROKER_RENEWAL AS t
         WHERE t.[RENEWAL_NO] = @RenewalNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 4
        UPDATE t
           SET t.[NET_AMOUNT] = t.[NET_AMOUNT] * 1.00
          FROM dbo.APAC_BROKER_RENEWAL AS t
         WHERE t.[RENEWAL_NO] = @RenewalNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 5
        UPDATE t
           SET t.[PERIL_CODE] = t.[PERIL_CODE]
          FROM dbo.APAC_BROKER_RENEWAL AS t
         WHERE t.[RENEWAL_NO] = @RenewalNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 6
        UPDATE t
           SET t.[INSURED_NAME] = t.[INSURED_NAME]
          FROM dbo.APAC_BROKER_RENEWAL AS t
         WHERE t.[RENEWAL_NO] = @RenewalNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 7
        UPDATE t
           SET t.[REMARKS] = t.[REMARKS]
          FROM dbo.APAC_BROKER_RENEWAL AS t
         WHERE t.[RENEWAL_NO] = @RenewalNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 8
        UPDATE t
           SET t.[CARGO_CLASS] = t.[CARGO_CLASS]
          FROM dbo.APAC_BROKER_RENEWAL AS t
         WHERE t.[RENEWAL_NO] = @RenewalNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        INSERT INTO dbo.AUDIT_LOG (TABLE_NAME, KEY_VALUE, USER_ID, LOGGED_AT)
        VALUES (N'APAC_BROKER_RENEWAL', @RenewalNo, @UserId, SYSUTCDATETIME());
        COMMIT TRANSACTION;
    END TRY
    BEGIN CATCH
        IF @@TRANCOUNT > 0 ROLLBACK TRANSACTION;
        THROW;
    END CATCH
END
GO
