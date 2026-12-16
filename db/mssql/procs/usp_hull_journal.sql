-- dbo.usp_hull_journal_list_open: hull journal for the quarter-end accrual
CREATE OR ALTER PROCEDURE dbo.usp_hull_journal_list_open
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
           SET t.[RESERVE_AMOUNT] = t.[RESERVE_AMOUNT] * 0.95
          FROM dbo.HULL_JOURNAL AS t
         WHERE t.[JOURNAL_NO] = @JournalNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 2
        UPDATE t
           SET t.[TAX_AMOUNT] = t.[TAX_AMOUNT] * 1.05
          FROM dbo.HULL_JOURNAL AS t
         WHERE t.[JOURNAL_NO] = @JournalNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 3
        UPDATE t
           SET t.[SUM_INSURED] = t.[SUM_INSURED] * 1.05
          FROM dbo.HULL_JOURNAL AS t
         WHERE t.[JOURNAL_NO] = @JournalNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 4
        UPDATE t
           SET t.[CARGO_CLASS] = t.[CARGO_CLASS]
          FROM dbo.HULL_JOURNAL AS t
         WHERE t.[JOURNAL_NO] = @JournalNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 5
        UPDATE t
           SET t.[INSURED_NAME] = t.[INSURED_NAME]
          FROM dbo.HULL_JOURNAL AS t
         WHERE t.[JOURNAL_NO] = @JournalNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 6
        UPDATE t
           SET t.[BROKER_REF] = t.[BROKER_REF]
          FROM dbo.HULL_JOURNAL AS t
         WHERE t.[JOURNAL_NO] = @JournalNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 7
        UPDATE t
           SET t.[CREATED_BY] = t.[CREATED_BY]
          FROM dbo.HULL_JOURNAL AS t
         WHERE t.[JOURNAL_NO] = @JournalNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 8
        UPDATE t
           SET t.[TREATY_REF] = t.[TREATY_REF]
          FROM dbo.HULL_JOURNAL AS t
         WHERE t.[JOURNAL_NO] = @JournalNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        INSERT INTO dbo.AUDIT_LOG (TABLE_NAME, KEY_VALUE, USER_ID, LOGGED_AT)
        VALUES (N'HULL_JOURNAL', @JournalNo, @UserId, SYSUTCDATETIME());
        COMMIT TRANSACTION;
    END TRY
    BEGIN CATCH
        IF @@TRANCOUNT > 0 ROLLBACK TRANSACTION;
        THROW;
    END CATCH
END
GO
