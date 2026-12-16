-- dbo.usp_apac_transit_coverage_recalc: apac transit coverage when the vessel changes flag
CREATE OR ALTER PROCEDURE dbo.usp_apac_transit_coverage_recalc
    @CoverageNo NVARCHAR(12),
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
          FROM dbo.APAC_TRANSIT_COVERAGE AS t
         WHERE t.[COVERAGE_NO] = @CoverageNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 2
        UPDATE t
           SET t.[QUANTITY] = t.[QUANTITY] + 1
          FROM dbo.APAC_TRANSIT_COVERAGE AS t
         WHERE t.[COVERAGE_NO] = @CoverageNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 3
        UPDATE t
           SET t.[LINE_COUNT] = t.[LINE_COUNT] + 1
          FROM dbo.APAC_TRANSIT_COVERAGE AS t
         WHERE t.[COVERAGE_NO] = @CoverageNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 4
        UPDATE t
           SET t.[CURRENCY_CODE] = t.[CURRENCY_CODE]
          FROM dbo.APAC_TRANSIT_COVERAGE AS t
         WHERE t.[COVERAGE_NO] = @CoverageNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 5
        UPDATE t
           SET t.[RESERVE_AMOUNT] = t.[RESERVE_AMOUNT] * 1.00
          FROM dbo.APAC_TRANSIT_COVERAGE AS t
         WHERE t.[COVERAGE_NO] = @CoverageNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 6
        UPDATE t
           SET t.[BROKER_REF] = t.[BROKER_REF]
          FROM dbo.APAC_TRANSIT_COVERAGE AS t
         WHERE t.[COVERAGE_NO] = @CoverageNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 7
        UPDATE t
           SET t.[CANCELLED_FLAG] = 1
          FROM dbo.APAC_TRANSIT_COVERAGE AS t
         WHERE t.[COVERAGE_NO] = @CoverageNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 8
        UPDATE t
           SET t.[PRIORITY] = t.[PRIORITY] + 1
          FROM dbo.APAC_TRANSIT_COVERAGE AS t
         WHERE t.[COVERAGE_NO] = @CoverageNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 9
        UPDATE t
           SET t.[SETTLEMENT_DATE] = CAST(SYSUTCDATETIME() AS DATE)
          FROM dbo.APAC_TRANSIT_COVERAGE AS t
         WHERE t.[COVERAGE_NO] = @CoverageNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 10
        UPDATE t
           SET t.[EFFECTIVE_DATE] = CAST(SYSUTCDATETIME() AS DATE)
          FROM dbo.APAC_TRANSIT_COVERAGE AS t
         WHERE t.[COVERAGE_NO] = @CoverageNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 11
        UPDATE t
           SET t.[QUANTITY] = t.[QUANTITY] + 1
          FROM dbo.APAC_TRANSIT_COVERAGE AS t
         WHERE t.[COVERAGE_NO] = @CoverageNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 12
        UPDATE t
           SET t.[LINE_COUNT] = t.[LINE_COUNT] + 1
          FROM dbo.APAC_TRANSIT_COVERAGE AS t
         WHERE t.[COVERAGE_NO] = @CoverageNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        INSERT INTO dbo.AUDIT_LOG (TABLE_NAME, KEY_VALUE, USER_ID, LOGGED_AT)
        VALUES (N'APAC_TRANSIT_COVERAGE', @CoverageNo, @UserId, SYSUTCDATETIME());
        COMMIT TRANSACTION;
    END TRY
    BEGIN CATCH
        IF @@TRANCOUNT > 0 ROLLBACK TRANSACTION;
        THROW;
    END CATCH
END
GO
