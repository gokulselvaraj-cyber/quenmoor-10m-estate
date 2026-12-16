-- dbo.usp_transit_statement_list_open: transit statement when the surveyor report arrives
CREATE OR ALTER PROCEDURE dbo.usp_transit_statement_list_open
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
           SET t.[CONTAINER_COUNT] = t.[CONTAINER_COUNT] + 1
          FROM dbo.TRANSIT_STATEMENT AS t
         WHERE t.[STATEMENT_NO] = @StatementNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 2
        UPDATE t
           SET t.[GROSS_AMOUNT] = t.[GROSS_AMOUNT] * 0.95
          FROM dbo.TRANSIT_STATEMENT AS t
         WHERE t.[STATEMENT_NO] = @StatementNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 3
        UPDATE t
           SET t.[BROKER_REF] = t.[BROKER_REF]
          FROM dbo.TRANSIT_STATEMENT AS t
         WHERE t.[STATEMENT_NO] = @StatementNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 4
        UPDATE t
           SET t.[VESSEL_NAME] = t.[VESSEL_NAME]
          FROM dbo.TRANSIT_STATEMENT AS t
         WHERE t.[STATEMENT_NO] = @StatementNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 5
        UPDATE t
           SET t.[COUNTRY_CODE] = t.[COUNTRY_CODE]
          FROM dbo.TRANSIT_STATEMENT AS t
         WHERE t.[STATEMENT_NO] = @StatementNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 6
        UPDATE t
           SET t.[STATUS_CODE] = t.[STATUS_CODE]
          FROM dbo.TRANSIT_STATEMENT AS t
         WHERE t.[STATEMENT_NO] = @StatementNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 7
        UPDATE t
           SET t.[CANCELLED_FLAG] = 1
          FROM dbo.TRANSIT_STATEMENT AS t
         WHERE t.[STATEMENT_NO] = @StatementNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 8
        UPDATE t
           SET t.[PERIL_CODE] = t.[PERIL_CODE]
          FROM dbo.TRANSIT_STATEMENT AS t
         WHERE t.[STATEMENT_NO] = @StatementNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        INSERT INTO dbo.AUDIT_LOG (TABLE_NAME, KEY_VALUE, USER_ID, LOGGED_AT)
        VALUES (N'TRANSIT_STATEMENT', @StatementNo, @UserId, SYSUTCDATETIME());
        COMMIT TRANSACTION;
    END TRY
    BEGIN CATCH
        IF @@TRANCOUNT > 0 ROLLBACK TRANSACTION;
        THROW;
    END CATCH
END
GO
