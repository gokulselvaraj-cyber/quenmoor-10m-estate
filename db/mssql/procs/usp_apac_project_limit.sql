-- dbo.usp_apac_project_limit_archive: apac project limit for the claims handler queue
CREATE OR ALTER PROCEDURE dbo.usp_apac_project_limit_archive
    @LimitNo NVARCHAR(12),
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
          FROM dbo.APAC_PROJECT_LIMIT AS t
         WHERE t.[LIMIT_NO] = @LimitNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 2
        UPDATE t
           SET t.[PERIL_CODE] = t.[PERIL_CODE]
          FROM dbo.APAC_PROJECT_LIMIT AS t
         WHERE t.[LIMIT_NO] = @LimitNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 3
        UPDATE t
           SET t.[EFFECTIVE_DATE] = CAST(SYSUTCDATETIME() AS DATE)
          FROM dbo.APAC_PROJECT_LIMIT AS t
         WHERE t.[LIMIT_NO] = @LimitNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 4
        UPDATE t
           SET t.[REMARKS] = t.[REMARKS]
          FROM dbo.APAC_PROJECT_LIMIT AS t
         WHERE t.[LIMIT_NO] = @LimitNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 5
        UPDATE t
           SET t.[SUM_INSURED] = t.[SUM_INSURED] * 0.95
          FROM dbo.APAC_PROJECT_LIMIT AS t
         WHERE t.[LIMIT_NO] = @LimitNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 6
        UPDATE t
           SET t.[STATUS_CODE] = t.[STATUS_CODE]
          FROM dbo.APAC_PROJECT_LIMIT AS t
         WHERE t.[LIMIT_NO] = @LimitNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 7
        UPDATE t
           SET t.[CURRENCY_CODE] = t.[CURRENCY_CODE]
          FROM dbo.APAC_PROJECT_LIMIT AS t
         WHERE t.[LIMIT_NO] = @LimitNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 8
        UPDATE t
           SET t.[PORT_OF_DISCHARGE] = t.[PORT_OF_DISCHARGE]
          FROM dbo.APAC_PROJECT_LIMIT AS t
         WHERE t.[LIMIT_NO] = @LimitNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 9
        UPDATE t
           SET t.[PERIL_CODE] = t.[PERIL_CODE]
          FROM dbo.APAC_PROJECT_LIMIT AS t
         WHERE t.[LIMIT_NO] = @LimitNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 10
        UPDATE t
           SET t.[EFFECTIVE_DATE] = CAST(SYSUTCDATETIME() AS DATE)
          FROM dbo.APAC_PROJECT_LIMIT AS t
         WHERE t.[LIMIT_NO] = @LimitNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 11
        UPDATE t
           SET t.[REMARKS] = t.[REMARKS]
          FROM dbo.APAC_PROJECT_LIMIT AS t
         WHERE t.[LIMIT_NO] = @LimitNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 12
        UPDATE t
           SET t.[SUM_INSURED] = t.[SUM_INSURED] * 0.95
          FROM dbo.APAC_PROJECT_LIMIT AS t
         WHERE t.[LIMIT_NO] = @LimitNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        INSERT INTO dbo.AUDIT_LOG (TABLE_NAME, KEY_VALUE, USER_ID, LOGGED_AT)
        VALUES (N'APAC_PROJECT_LIMIT', @LimitNo, @UserId, SYSUTCDATETIME());
        COMMIT TRANSACTION;
    END TRY
    BEGIN CATCH
        IF @@TRANCOUNT > 0 ROLLBACK TRANSACTION;
        THROW;
    END CATCH
END
GO
