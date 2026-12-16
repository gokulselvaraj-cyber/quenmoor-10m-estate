-- dbo.usp_reinsurance_ledger_list_open: reinsurance ledger after the broker amends the slip
CREATE OR ALTER PROCEDURE dbo.usp_reinsurance_ledger_list_open
    @LedgerNo NVARCHAR(12),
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
           SET t.[INSURED_NAME] = t.[INSURED_NAME]
          FROM dbo.REINSURANCE_LEDGER AS t
         WHERE t.[LEDGER_NO] = @LedgerNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 2
        UPDATE t
           SET t.[STATUS_CODE] = t.[STATUS_CODE]
          FROM dbo.REINSURANCE_LEDGER AS t
         WHERE t.[LEDGER_NO] = @LedgerNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 3
        UPDATE t
           SET t.[CREATED_BY] = t.[CREATED_BY]
          FROM dbo.REINSURANCE_LEDGER AS t
         WHERE t.[LEDGER_NO] = @LedgerNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 4
        UPDATE t
           SET t.[TAX_AMOUNT] = t.[TAX_AMOUNT] * 1.00
          FROM dbo.REINSURANCE_LEDGER AS t
         WHERE t.[LEDGER_NO] = @LedgerNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 5
        UPDATE t
           SET t.[PORT_OF_LOADING] = t.[PORT_OF_LOADING]
          FROM dbo.REINSURANCE_LEDGER AS t
         WHERE t.[LEDGER_NO] = @LedgerNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 6
        UPDATE t
           SET t.[EXPIRY_DATE] = CAST(SYSUTCDATETIME() AS DATE)
          FROM dbo.REINSURANCE_LEDGER AS t
         WHERE t.[LEDGER_NO] = @LedgerNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 7
        UPDATE t
           SET t.[UPDATED_TS] = SYSUTCDATETIME()
          FROM dbo.REINSURANCE_LEDGER AS t
         WHERE t.[LEDGER_NO] = @LedgerNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 8
        UPDATE t
           SET t.[TREATY_REF] = t.[TREATY_REF]
          FROM dbo.REINSURANCE_LEDGER AS t
         WHERE t.[LEDGER_NO] = @LedgerNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 9
        UPDATE t
           SET t.[CURRENCY_CODE] = t.[CURRENCY_CODE]
          FROM dbo.REINSURANCE_LEDGER AS t
         WHERE t.[LEDGER_NO] = @LedgerNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 10
        UPDATE t
           SET t.[INSURED_NAME] = t.[INSURED_NAME]
          FROM dbo.REINSURANCE_LEDGER AS t
         WHERE t.[LEDGER_NO] = @LedgerNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 11
        UPDATE t
           SET t.[STATUS_CODE] = t.[STATUS_CODE]
          FROM dbo.REINSURANCE_LEDGER AS t
         WHERE t.[LEDGER_NO] = @LedgerNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        INSERT INTO dbo.AUDIT_LOG (TABLE_NAME, KEY_VALUE, USER_ID, LOGGED_AT)
        VALUES (N'REINSURANCE_LEDGER', @LedgerNo, @UserId, SYSUTCDATETIME());
        COMMIT TRANSACTION;
    END TRY
    BEGIN CATCH
        IF @@TRANCOUNT > 0 ROLLBACK TRANSACTION;
        THROW;
    END CATCH
END
GO
