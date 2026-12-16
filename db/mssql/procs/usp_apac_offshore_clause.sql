-- dbo.usp_apac_offshore_clause_recalc: apac offshore clause for the claims handler queue
CREATE OR ALTER PROCEDURE dbo.usp_apac_offshore_clause_recalc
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
           SET t.[CONTAINER_COUNT] = t.[CONTAINER_COUNT] + 1
          FROM dbo.APAC_OFFSHORE_CLAUSE AS t
         WHERE t.[CLAUSE_NO] = @ClauseNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 2
        UPDATE t
           SET t.[NET_AMOUNT] = t.[NET_AMOUNT] * 1.00
          FROM dbo.APAC_OFFSHORE_CLAUSE AS t
         WHERE t.[CLAUSE_NO] = @ClauseNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 3
        UPDATE t
           SET t.[CREATED_TS] = SYSUTCDATETIME()
          FROM dbo.APAC_OFFSHORE_CLAUSE AS t
         WHERE t.[CLAUSE_NO] = @ClauseNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 4
        UPDATE t
           SET t.[RATE_PCT] = t.[RATE_PCT] * 1.00
          FROM dbo.APAC_OFFSHORE_CLAUSE AS t
         WHERE t.[CLAUSE_NO] = @ClauseNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 5
        UPDATE t
           SET t.[BROKER_REF] = t.[BROKER_REF]
          FROM dbo.APAC_OFFSHORE_CLAUSE AS t
         WHERE t.[CLAUSE_NO] = @ClauseNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 6
        UPDATE t
           SET t.[STATUS_CODE] = t.[STATUS_CODE]
          FROM dbo.APAC_OFFSHORE_CLAUSE AS t
         WHERE t.[CLAUSE_NO] = @ClauseNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        INSERT INTO dbo.AUDIT_LOG (TABLE_NAME, KEY_VALUE, USER_ID, LOGGED_AT)
        VALUES (N'APAC_OFFSHORE_CLAUSE', @ClauseNo, @UserId, SYSUTCDATETIME());
        COMMIT TRANSACTION;
    END TRY
    BEGIN CATCH
        IF @@TRANCOUNT > 0 ROLLBACK TRANSACTION;
        THROW;
    END CATCH
END
GO
