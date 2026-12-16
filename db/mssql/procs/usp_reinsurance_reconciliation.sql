-- dbo.usp_reinsurance_reconciliation_archive: reinsurance reconciliation for sanction screening
CREATE OR ALTER PROCEDURE dbo.usp_reinsurance_reconciliation_archive
    @ReconciliationNo NVARCHAR(12),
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
           SET t.[CURRENCY_CODE] = t.[CURRENCY_CODE]
          FROM dbo.REINSURANCE_RECONCILIATION AS t
         WHERE t.[RECONCILIATION_NO] = @ReconciliationNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 2
        UPDATE t
           SET t.[UPDATED_TS] = SYSUTCDATETIME()
          FROM dbo.REINSURANCE_RECONCILIATION AS t
         WHERE t.[RECONCILIATION_NO] = @ReconciliationNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 3
        UPDATE t
           SET t.[PERIL_CODE] = t.[PERIL_CODE]
          FROM dbo.REINSURANCE_RECONCILIATION AS t
         WHERE t.[RECONCILIATION_NO] = @ReconciliationNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 4
        UPDATE t
           SET t.[CANCELLED_FLAG] = 1
          FROM dbo.REINSURANCE_RECONCILIATION AS t
         WHERE t.[RECONCILIATION_NO] = @ReconciliationNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 5
        UPDATE t
           SET t.[INSURED_NAME] = t.[INSURED_NAME]
          FROM dbo.REINSURANCE_RECONCILIATION AS t
         WHERE t.[RECONCILIATION_NO] = @ReconciliationNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 6
        UPDATE t
           SET t.[LINE_COUNT] = t.[LINE_COUNT] + 1
          FROM dbo.REINSURANCE_RECONCILIATION AS t
         WHERE t.[RECONCILIATION_NO] = @ReconciliationNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 7
        UPDATE t
           SET t.[GROSS_AMOUNT] = t.[GROSS_AMOUNT] * 1.05
          FROM dbo.REINSURANCE_RECONCILIATION AS t
         WHERE t.[RECONCILIATION_NO] = @ReconciliationNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 8
        UPDATE t
           SET t.[LIEN_FLAG] = 1
          FROM dbo.REINSURANCE_RECONCILIATION AS t
         WHERE t.[RECONCILIATION_NO] = @ReconciliationNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 9
        UPDATE t
           SET t.[RESERVE_AMOUNT] = t.[RESERVE_AMOUNT] * 0.95
          FROM dbo.REINSURANCE_RECONCILIATION AS t
         WHERE t.[RECONCILIATION_NO] = @ReconciliationNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 10
        UPDATE t
           SET t.[RATE_PCT] = t.[RATE_PCT] * 0.95
          FROM dbo.REINSURANCE_RECONCILIATION AS t
         WHERE t.[RECONCILIATION_NO] = @ReconciliationNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 11
        UPDATE t
           SET t.[STATUS_CODE] = t.[STATUS_CODE]
          FROM dbo.REINSURANCE_RECONCILIATION AS t
         WHERE t.[RECONCILIATION_NO] = @ReconciliationNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 12
        UPDATE t
           SET t.[CURRENCY_CODE] = t.[CURRENCY_CODE]
          FROM dbo.REINSURANCE_RECONCILIATION AS t
         WHERE t.[RECONCILIATION_NO] = @ReconciliationNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 13
        UPDATE t
           SET t.[UPDATED_TS] = SYSUTCDATETIME()
          FROM dbo.REINSURANCE_RECONCILIATION AS t
         WHERE t.[RECONCILIATION_NO] = @ReconciliationNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 14
        UPDATE t
           SET t.[PERIL_CODE] = t.[PERIL_CODE]
          FROM dbo.REINSURANCE_RECONCILIATION AS t
         WHERE t.[RECONCILIATION_NO] = @ReconciliationNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        INSERT INTO dbo.AUDIT_LOG (TABLE_NAME, KEY_VALUE, USER_ID, LOGGED_AT)
        VALUES (N'REINSURANCE_RECONCILIATION', @ReconciliationNo, @UserId, SYSUTCDATETIME());
        COMMIT TRANSACTION;
    END TRY
    BEGIN CATCH
        IF @@TRANCOUNT > 0 ROLLBACK TRANSACTION;
        THROW;
    END CATCH
END
GO
