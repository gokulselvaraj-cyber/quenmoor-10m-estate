-- dbo.usp_apac_reinsurance_clause_recalc: apac reinsurance clause for sanction screening
CREATE OR ALTER PROCEDURE dbo.usp_apac_reinsurance_clause_recalc
    @ClauseNo NVARCHAR(12),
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
           SET t.[RATE_PCT] = t.[RATE_PCT] * 1.00
          FROM dbo.APAC_REINSURANCE_CLAUSE AS t
         WHERE t.[CLAUSE_NO] = @ClauseNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 2
        UPDATE t
           SET t.[PERIL_CODE] = t.[PERIL_CODE]
          FROM dbo.APAC_REINSURANCE_CLAUSE AS t
         WHERE t.[CLAUSE_NO] = @ClauseNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 3
        UPDATE t
           SET t.[CONTAINER_COUNT] = t.[CONTAINER_COUNT] + 1
          FROM dbo.APAC_REINSURANCE_CLAUSE AS t
         WHERE t.[CLAUSE_NO] = @ClauseNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 4
        UPDATE t
           SET t.[CARGO_CLASS] = t.[CARGO_CLASS]
          FROM dbo.APAC_REINSURANCE_CLAUSE AS t
         WHERE t.[CLAUSE_NO] = @ClauseNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 5
        UPDATE t
           SET t.[QUANTITY] = t.[QUANTITY] + 1
          FROM dbo.APAC_REINSURANCE_CLAUSE AS t
         WHERE t.[CLAUSE_NO] = @ClauseNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 6
        UPDATE t
           SET t.[VESSEL_NAME] = t.[VESSEL_NAME]
          FROM dbo.APAC_REINSURANCE_CLAUSE AS t
         WHERE t.[CLAUSE_NO] = @ClauseNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 7
        UPDATE t
           SET t.[CREATED_BY] = t.[CREATED_BY]
          FROM dbo.APAC_REINSURANCE_CLAUSE AS t
         WHERE t.[CLAUSE_NO] = @ClauseNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 8
        UPDATE t
           SET t.[RATE_PCT] = t.[RATE_PCT] * 0.95
          FROM dbo.APAC_REINSURANCE_CLAUSE AS t
         WHERE t.[CLAUSE_NO] = @ClauseNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 9
        UPDATE t
           SET t.[PERIL_CODE] = t.[PERIL_CODE]
          FROM dbo.APAC_REINSURANCE_CLAUSE AS t
         WHERE t.[CLAUSE_NO] = @ClauseNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 10
        UPDATE t
           SET t.[CONTAINER_COUNT] = t.[CONTAINER_COUNT] + 1
          FROM dbo.APAC_REINSURANCE_CLAUSE AS t
         WHERE t.[CLAUSE_NO] = @ClauseNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 11
        UPDATE t
           SET t.[CARGO_CLASS] = t.[CARGO_CLASS]
          FROM dbo.APAC_REINSURANCE_CLAUSE AS t
         WHERE t.[CLAUSE_NO] = @ClauseNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 12
        UPDATE t
           SET t.[QUANTITY] = t.[QUANTITY] + 1
          FROM dbo.APAC_REINSURANCE_CLAUSE AS t
         WHERE t.[CLAUSE_NO] = @ClauseNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 13
        UPDATE t
           SET t.[VESSEL_NAME] = t.[VESSEL_NAME]
          FROM dbo.APAC_REINSURANCE_CLAUSE AS t
         WHERE t.[CLAUSE_NO] = @ClauseNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        INSERT INTO dbo.AUDIT_LOG (TABLE_NAME, KEY_VALUE, USER_ID, LOGGED_AT)
        VALUES (N'APAC_REINSURANCE_CLAUSE', @ClauseNo, @UserId, SYSUTCDATETIME());
        COMMIT TRANSACTION;
    END TRY
    BEGIN CATCH
        IF @@TRANCOUNT > 0 ROLLBACK TRANSACTION;
        THROW;
    END CATCH
END
GO
