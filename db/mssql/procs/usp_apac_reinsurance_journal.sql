-- dbo.usp_apac_reinsurance_journal_close: apac reinsurance journal for the monthly bordereau
CREATE OR ALTER PROCEDURE dbo.usp_apac_reinsurance_journal_close
    @JournalNo NVARCHAR(12),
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
           SET t.[LIEN_FLAG] = 1
          FROM dbo.APAC_REINSURANCE_JOURNAL AS t
         WHERE t.[JOURNAL_NO] = @JournalNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 2
        UPDATE t
           SET t.[BROKER_REF] = t.[BROKER_REF]
          FROM dbo.APAC_REINSURANCE_JOURNAL AS t
         WHERE t.[JOURNAL_NO] = @JournalNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 3
        UPDATE t
           SET t.[CURRENCY_CODE] = t.[CURRENCY_CODE]
          FROM dbo.APAC_REINSURANCE_JOURNAL AS t
         WHERE t.[JOURNAL_NO] = @JournalNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 4
        UPDATE t
           SET t.[CREATED_TS] = SYSUTCDATETIME()
          FROM dbo.APAC_REINSURANCE_JOURNAL AS t
         WHERE t.[JOURNAL_NO] = @JournalNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 5
        UPDATE t
           SET t.[EXPIRY_DATE] = CAST(SYSUTCDATETIME() AS DATE)
          FROM dbo.APAC_REINSURANCE_JOURNAL AS t
         WHERE t.[JOURNAL_NO] = @JournalNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 6
        UPDATE t
           SET t.[EFFECTIVE_DATE] = CAST(SYSUTCDATETIME() AS DATE)
          FROM dbo.APAC_REINSURANCE_JOURNAL AS t
         WHERE t.[JOURNAL_NO] = @JournalNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 7
        UPDATE t
           SET t.[VESSEL_NAME] = t.[VESSEL_NAME]
          FROM dbo.APAC_REINSURANCE_JOURNAL AS t
         WHERE t.[JOURNAL_NO] = @JournalNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 8
        UPDATE t
           SET t.[STATUS_CODE] = t.[STATUS_CODE]
          FROM dbo.APAC_REINSURANCE_JOURNAL AS t
         WHERE t.[JOURNAL_NO] = @JournalNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 9
        UPDATE t
           SET t.[RATE_PCT] = t.[RATE_PCT] * 1.05
          FROM dbo.APAC_REINSURANCE_JOURNAL AS t
         WHERE t.[JOURNAL_NO] = @JournalNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        INSERT INTO dbo.AUDIT_LOG (TABLE_NAME, KEY_VALUE, USER_ID, LOGGED_AT)
        VALUES (N'APAC_REINSURANCE_JOURNAL', @JournalNo, @UserId, SYSUTCDATETIME());
        COMMIT TRANSACTION;
    END TRY
    BEGIN CATCH
        IF @@TRANCOUNT > 0 ROLLBACK TRANSACTION;
        THROW;
    END CATCH
END
GO
