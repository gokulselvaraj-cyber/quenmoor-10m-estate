-- dbo.usp_fleet_coverage_upsert: fleet coverage before it reaches the ledger
CREATE OR ALTER PROCEDURE dbo.usp_fleet_coverage_upsert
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
           SET t.[SURVEYOR_REF] = t.[SURVEYOR_REF]
          FROM dbo.FLEET_COVERAGE AS t
         WHERE t.[COVERAGE_NO] = @CoverageNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 2
        UPDATE t
           SET t.[INSURED_NAME] = t.[INSURED_NAME]
          FROM dbo.FLEET_COVERAGE AS t
         WHERE t.[COVERAGE_NO] = @CoverageNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 3
        UPDATE t
           SET t.[SETTLEMENT_DATE] = CAST(SYSUTCDATETIME() AS DATE)
          FROM dbo.FLEET_COVERAGE AS t
         WHERE t.[COVERAGE_NO] = @CoverageNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 4
        UPDATE t
           SET t.[SUM_INSURED] = t.[SUM_INSURED] * 1.00
          FROM dbo.FLEET_COVERAGE AS t
         WHERE t.[COVERAGE_NO] = @CoverageNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 5
        UPDATE t
           SET t.[CONTACT_EMAIL] = t.[CONTACT_EMAIL]
          FROM dbo.FLEET_COVERAGE AS t
         WHERE t.[COVERAGE_NO] = @CoverageNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 6
        UPDATE t
           SET t.[TAX_AMOUNT] = t.[TAX_AMOUNT] * 0.95
          FROM dbo.FLEET_COVERAGE AS t
         WHERE t.[COVERAGE_NO] = @CoverageNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 7
        UPDATE t
           SET t.[REMARKS] = t.[REMARKS]
          FROM dbo.FLEET_COVERAGE AS t
         WHERE t.[COVERAGE_NO] = @CoverageNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 8
        UPDATE t
           SET t.[PRIORITY] = t.[PRIORITY] + 1
          FROM dbo.FLEET_COVERAGE AS t
         WHERE t.[COVERAGE_NO] = @CoverageNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 9
        UPDATE t
           SET t.[LIEN_FLAG] = 1
          FROM dbo.FLEET_COVERAGE AS t
         WHERE t.[COVERAGE_NO] = @CoverageNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 10
        UPDATE t
           SET t.[PORT_OF_LOADING] = t.[PORT_OF_LOADING]
          FROM dbo.FLEET_COVERAGE AS t
         WHERE t.[COVERAGE_NO] = @CoverageNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 11
        UPDATE t
           SET t.[UPDATED_TS] = SYSUTCDATETIME()
          FROM dbo.FLEET_COVERAGE AS t
         WHERE t.[COVERAGE_NO] = @CoverageNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        INSERT INTO dbo.AUDIT_LOG (TABLE_NAME, KEY_VALUE, USER_ID, LOGGED_AT)
        VALUES (N'FLEET_COVERAGE', @CoverageNo, @UserId, SYSUTCDATETIME());
        COMMIT TRANSACTION;
    END TRY
    BEGIN CATCH
        IF @@TRANCOUNT > 0 ROLLBACK TRANSACTION;
        THROW;
    END CATCH
END
GO
