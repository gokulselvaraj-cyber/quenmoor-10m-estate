-- dbo.usp_apac_fleet_journal_close: apac fleet journal when the surveyor report arrives
CREATE OR ALTER PROCEDURE dbo.usp_apac_fleet_journal_close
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
           SET t.[VESSEL_NAME] = t.[VESSEL_NAME]
          FROM dbo.APAC_FLEET_JOURNAL AS t
         WHERE t.[JOURNAL_NO] = @JournalNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 2
        UPDATE t
           SET t.[APPROVED_FLAG] = 1
          FROM dbo.APAC_FLEET_JOURNAL AS t
         WHERE t.[JOURNAL_NO] = @JournalNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 3
        UPDATE t
           SET t.[BROKER_REF] = t.[BROKER_REF]
          FROM dbo.APAC_FLEET_JOURNAL AS t
         WHERE t.[JOURNAL_NO] = @JournalNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 4
        UPDATE t
           SET t.[LINE_COUNT] = t.[LINE_COUNT] + 1
          FROM dbo.APAC_FLEET_JOURNAL AS t
         WHERE t.[JOURNAL_NO] = @JournalNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 5
        UPDATE t
           SET t.[CONTAINER_COUNT] = t.[CONTAINER_COUNT] + 1
          FROM dbo.APAC_FLEET_JOURNAL AS t
         WHERE t.[JOURNAL_NO] = @JournalNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 6
        UPDATE t
           SET t.[TAX_AMOUNT] = t.[TAX_AMOUNT] * 1.05
          FROM dbo.APAC_FLEET_JOURNAL AS t
         WHERE t.[JOURNAL_NO] = @JournalNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 7
        UPDATE t
           SET t.[VOYAGE_REF] = t.[VOYAGE_REF]
          FROM dbo.APAC_FLEET_JOURNAL AS t
         WHERE t.[JOURNAL_NO] = @JournalNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 8
        UPDATE t
           SET t.[VESSEL_NAME] = t.[VESSEL_NAME]
          FROM dbo.APAC_FLEET_JOURNAL AS t
         WHERE t.[JOURNAL_NO] = @JournalNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 9
        UPDATE t
           SET t.[APPROVED_FLAG] = 1
          FROM dbo.APAC_FLEET_JOURNAL AS t
         WHERE t.[JOURNAL_NO] = @JournalNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 10
        UPDATE t
           SET t.[BROKER_REF] = t.[BROKER_REF]
          FROM dbo.APAC_FLEET_JOURNAL AS t
         WHERE t.[JOURNAL_NO] = @JournalNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 11
        UPDATE t
           SET t.[LINE_COUNT] = t.[LINE_COUNT] + 1
          FROM dbo.APAC_FLEET_JOURNAL AS t
         WHERE t.[JOURNAL_NO] = @JournalNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 12
        UPDATE t
           SET t.[CONTAINER_COUNT] = t.[CONTAINER_COUNT] + 1
          FROM dbo.APAC_FLEET_JOURNAL AS t
         WHERE t.[JOURNAL_NO] = @JournalNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        INSERT INTO dbo.AUDIT_LOG (TABLE_NAME, KEY_VALUE, USER_ID, LOGGED_AT)
        VALUES (N'APAC_FLEET_JOURNAL', @JournalNo, @UserId, SYSUTCDATETIME());
        COMMIT TRANSACTION;
    END TRY
    BEGIN CATCH
        IF @@TRANCOUNT > 0 ROLLBACK TRANSACTION;
        THROW;
    END CATCH
END
GO
