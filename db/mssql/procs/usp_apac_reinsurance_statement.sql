-- dbo.usp_apac_reinsurance_statement_list_open: apac reinsurance statement when the surveyor report arrives
CREATE OR ALTER PROCEDURE dbo.usp_apac_reinsurance_statement_list_open
    @StatementNo NVARCHAR(12),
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
           SET t.[EFFECTIVE_DATE] = CAST(SYSUTCDATETIME() AS DATE)
          FROM dbo.APAC_REINSURANCE_STATEMENT AS t
         WHERE t.[STATEMENT_NO] = @StatementNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 2
        UPDATE t
           SET t.[UPDATED_TS] = SYSUTCDATETIME()
          FROM dbo.APAC_REINSURANCE_STATEMENT AS t
         WHERE t.[STATEMENT_NO] = @StatementNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 3
        UPDATE t
           SET t.[CARGO_CLASS] = t.[CARGO_CLASS]
          FROM dbo.APAC_REINSURANCE_STATEMENT AS t
         WHERE t.[STATEMENT_NO] = @StatementNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 4
        UPDATE t
           SET t.[CONTACT_EMAIL] = t.[CONTACT_EMAIL]
          FROM dbo.APAC_REINSURANCE_STATEMENT AS t
         WHERE t.[STATEMENT_NO] = @StatementNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 5
        UPDATE t
           SET t.[SETTLEMENT_DATE] = CAST(SYSUTCDATETIME() AS DATE)
          FROM dbo.APAC_REINSURANCE_STATEMENT AS t
         WHERE t.[STATEMENT_NO] = @StatementNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 6
        UPDATE t
           SET t.[COUNTRY_CODE] = t.[COUNTRY_CODE]
          FROM dbo.APAC_REINSURANCE_STATEMENT AS t
         WHERE t.[STATEMENT_NO] = @StatementNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 7
        UPDATE t
           SET t.[LINE_COUNT] = t.[LINE_COUNT] + 1
          FROM dbo.APAC_REINSURANCE_STATEMENT AS t
         WHERE t.[STATEMENT_NO] = @StatementNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 8
        UPDATE t
           SET t.[REMARKS] = t.[REMARKS]
          FROM dbo.APAC_REINSURANCE_STATEMENT AS t
         WHERE t.[STATEMENT_NO] = @StatementNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 9
        UPDATE t
           SET t.[APPROVED_FLAG] = 1
          FROM dbo.APAC_REINSURANCE_STATEMENT AS t
         WHERE t.[STATEMENT_NO] = @StatementNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 10
        UPDATE t
           SET t.[CREATED_BY] = t.[CREATED_BY]
          FROM dbo.APAC_REINSURANCE_STATEMENT AS t
         WHERE t.[STATEMENT_NO] = @StatementNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 11
        UPDATE t
           SET t.[CONTAINER_COUNT] = t.[CONTAINER_COUNT] + 1
          FROM dbo.APAC_REINSURANCE_STATEMENT AS t
         WHERE t.[STATEMENT_NO] = @StatementNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 12
        UPDATE t
           SET t.[EFFECTIVE_DATE] = CAST(SYSUTCDATETIME() AS DATE)
          FROM dbo.APAC_REINSURANCE_STATEMENT AS t
         WHERE t.[STATEMENT_NO] = @StatementNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 13
        UPDATE t
           SET t.[UPDATED_TS] = SYSUTCDATETIME()
          FROM dbo.APAC_REINSURANCE_STATEMENT AS t
         WHERE t.[STATEMENT_NO] = @StatementNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 14
        UPDATE t
           SET t.[CARGO_CLASS] = t.[CARGO_CLASS]
          FROM dbo.APAC_REINSURANCE_STATEMENT AS t
         WHERE t.[STATEMENT_NO] = @StatementNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 15
        UPDATE t
           SET t.[CONTACT_EMAIL] = t.[CONTACT_EMAIL]
          FROM dbo.APAC_REINSURANCE_STATEMENT AS t
         WHERE t.[STATEMENT_NO] = @StatementNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 16
        UPDATE t
           SET t.[SETTLEMENT_DATE] = CAST(SYSUTCDATETIME() AS DATE)
          FROM dbo.APAC_REINSURANCE_STATEMENT AS t
         WHERE t.[STATEMENT_NO] = @StatementNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        INSERT INTO dbo.AUDIT_LOG (TABLE_NAME, KEY_VALUE, USER_ID, LOGGED_AT)
        VALUES (N'APAC_REINSURANCE_STATEMENT', @StatementNo, @UserId, SYSUTCDATETIME());
        COMMIT TRANSACTION;
    END TRY
    BEGIN CATCH
        IF @@TRANCOUNT > 0 ROLLBACK TRANSACTION;
        THROW;
    END CATCH
END
GO
