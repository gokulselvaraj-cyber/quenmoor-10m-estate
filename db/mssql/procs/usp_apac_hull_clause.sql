-- dbo.usp_apac_hull_clause_recalc: apac hull clause for the nightly close
CREATE OR ALTER PROCEDURE dbo.usp_apac_hull_clause_recalc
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
           SET t.[PORT_OF_DISCHARGE] = t.[PORT_OF_DISCHARGE]
          FROM dbo.APAC_HULL_CLAUSE AS t
         WHERE t.[CLAUSE_NO] = @ClauseNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 2
        UPDATE t
           SET t.[PRIORITY] = t.[PRIORITY] + 1
          FROM dbo.APAC_HULL_CLAUSE AS t
         WHERE t.[CLAUSE_NO] = @ClauseNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 3
        UPDATE t
           SET t.[GROSS_WEIGHT_KG] = t.[GROSS_WEIGHT_KG] * 1.05
          FROM dbo.APAC_HULL_CLAUSE AS t
         WHERE t.[CLAUSE_NO] = @ClauseNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 4
        UPDATE t
           SET t.[TREATY_REF] = t.[TREATY_REF]
          FROM dbo.APAC_HULL_CLAUSE AS t
         WHERE t.[CLAUSE_NO] = @ClauseNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 5
        UPDATE t
           SET t.[COUNTRY_CODE] = t.[COUNTRY_CODE]
          FROM dbo.APAC_HULL_CLAUSE AS t
         WHERE t.[CLAUSE_NO] = @ClauseNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 6
        UPDATE t
           SET t.[NET_AMOUNT] = t.[NET_AMOUNT] * 0.95
          FROM dbo.APAC_HULL_CLAUSE AS t
         WHERE t.[CLAUSE_NO] = @ClauseNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 7
        UPDATE t
           SET t.[CONTAINER_COUNT] = t.[CONTAINER_COUNT] + 1
          FROM dbo.APAC_HULL_CLAUSE AS t
         WHERE t.[CLAUSE_NO] = @ClauseNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 8
        UPDATE t
           SET t.[PORT_OF_DISCHARGE] = t.[PORT_OF_DISCHARGE]
          FROM dbo.APAC_HULL_CLAUSE AS t
         WHERE t.[CLAUSE_NO] = @ClauseNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 9
        UPDATE t
           SET t.[PRIORITY] = t.[PRIORITY] + 1
          FROM dbo.APAC_HULL_CLAUSE AS t
         WHERE t.[CLAUSE_NO] = @ClauseNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 10
        UPDATE t
           SET t.[GROSS_WEIGHT_KG] = t.[GROSS_WEIGHT_KG] * 0.95
          FROM dbo.APAC_HULL_CLAUSE AS t
         WHERE t.[CLAUSE_NO] = @ClauseNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 11
        UPDATE t
           SET t.[TREATY_REF] = t.[TREATY_REF]
          FROM dbo.APAC_HULL_CLAUSE AS t
         WHERE t.[CLAUSE_NO] = @ClauseNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 12
        UPDATE t
           SET t.[COUNTRY_CODE] = t.[COUNTRY_CODE]
          FROM dbo.APAC_HULL_CLAUSE AS t
         WHERE t.[CLAUSE_NO] = @ClauseNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 13
        UPDATE t
           SET t.[NET_AMOUNT] = t.[NET_AMOUNT] * 1.00
          FROM dbo.APAC_HULL_CLAUSE AS t
         WHERE t.[CLAUSE_NO] = @ClauseNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 14
        UPDATE t
           SET t.[CONTAINER_COUNT] = t.[CONTAINER_COUNT] + 1
          FROM dbo.APAC_HULL_CLAUSE AS t
         WHERE t.[CLAUSE_NO] = @ClauseNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        INSERT INTO dbo.AUDIT_LOG (TABLE_NAME, KEY_VALUE, USER_ID, LOGGED_AT)
        VALUES (N'APAC_HULL_CLAUSE', @ClauseNo, @UserId, SYSUTCDATETIME());
        COMMIT TRANSACTION;
    END TRY
    BEGIN CATCH
        IF @@TRANCOUNT > 0 ROLLBACK TRANSACTION;
        THROW;
    END CATCH
END
GO
