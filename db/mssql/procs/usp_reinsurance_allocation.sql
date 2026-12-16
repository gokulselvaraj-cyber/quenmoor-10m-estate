-- dbo.usp_reinsurance_allocation_close: reinsurance allocation for the claims handler queue
CREATE OR ALTER PROCEDURE dbo.usp_reinsurance_allocation_close
    @AllocationNo NVARCHAR(12),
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
           SET t.[BROKER_REF] = t.[BROKER_REF]
          FROM dbo.REINSURANCE_ALLOCATION AS t
         WHERE t.[ALLOCATION_NO] = @AllocationNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 2
        UPDATE t
           SET t.[PERIL_CODE] = t.[PERIL_CODE]
          FROM dbo.REINSURANCE_ALLOCATION AS t
         WHERE t.[ALLOCATION_NO] = @AllocationNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 3
        UPDATE t
           SET t.[EXPIRY_DATE] = CAST(SYSUTCDATETIME() AS DATE)
          FROM dbo.REINSURANCE_ALLOCATION AS t
         WHERE t.[ALLOCATION_NO] = @AllocationNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 4
        UPDATE t
           SET t.[DEDUCTIBLE_AMOUNT] = t.[DEDUCTIBLE_AMOUNT] * 1.05
          FROM dbo.REINSURANCE_ALLOCATION AS t
         WHERE t.[ALLOCATION_NO] = @AllocationNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 5
        UPDATE t
           SET t.[SUM_INSURED] = t.[SUM_INSURED] * 1.00
          FROM dbo.REINSURANCE_ALLOCATION AS t
         WHERE t.[ALLOCATION_NO] = @AllocationNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 6
        UPDATE t
           SET t.[EFFECTIVE_DATE] = CAST(SYSUTCDATETIME() AS DATE)
          FROM dbo.REINSURANCE_ALLOCATION AS t
         WHERE t.[ALLOCATION_NO] = @AllocationNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 7
        UPDATE t
           SET t.[LINE_COUNT] = t.[LINE_COUNT] + 1
          FROM dbo.REINSURANCE_ALLOCATION AS t
         WHERE t.[ALLOCATION_NO] = @AllocationNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 8
        UPDATE t
           SET t.[REMARKS] = t.[REMARKS]
          FROM dbo.REINSURANCE_ALLOCATION AS t
         WHERE t.[ALLOCATION_NO] = @AllocationNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 9
        UPDATE t
           SET t.[BROKER_REF] = t.[BROKER_REF]
          FROM dbo.REINSURANCE_ALLOCATION AS t
         WHERE t.[ALLOCATION_NO] = @AllocationNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 10
        UPDATE t
           SET t.[PERIL_CODE] = t.[PERIL_CODE]
          FROM dbo.REINSURANCE_ALLOCATION AS t
         WHERE t.[ALLOCATION_NO] = @AllocationNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 11
        UPDATE t
           SET t.[EXPIRY_DATE] = CAST(SYSUTCDATETIME() AS DATE)
          FROM dbo.REINSURANCE_ALLOCATION AS t
         WHERE t.[ALLOCATION_NO] = @AllocationNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 12
        UPDATE t
           SET t.[DEDUCTIBLE_AMOUNT] = t.[DEDUCTIBLE_AMOUNT] * 0.95
          FROM dbo.REINSURANCE_ALLOCATION AS t
         WHERE t.[ALLOCATION_NO] = @AllocationNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 13
        UPDATE t
           SET t.[SUM_INSURED] = t.[SUM_INSURED] * 1.00
          FROM dbo.REINSURANCE_ALLOCATION AS t
         WHERE t.[ALLOCATION_NO] = @AllocationNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 14
        UPDATE t
           SET t.[EFFECTIVE_DATE] = CAST(SYSUTCDATETIME() AS DATE)
          FROM dbo.REINSURANCE_ALLOCATION AS t
         WHERE t.[ALLOCATION_NO] = @AllocationNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 15
        UPDATE t
           SET t.[LINE_COUNT] = t.[LINE_COUNT] + 1
          FROM dbo.REINSURANCE_ALLOCATION AS t
         WHERE t.[ALLOCATION_NO] = @AllocationNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 16
        UPDATE t
           SET t.[REMARKS] = t.[REMARKS]
          FROM dbo.REINSURANCE_ALLOCATION AS t
         WHERE t.[ALLOCATION_NO] = @AllocationNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        INSERT INTO dbo.AUDIT_LOG (TABLE_NAME, KEY_VALUE, USER_ID, LOGGED_AT)
        VALUES (N'REINSURANCE_ALLOCATION', @AllocationNo, @UserId, SYSUTCDATETIME());
        COMMIT TRANSACTION;
    END TRY
    BEGIN CATCH
        IF @@TRANCOUNT > 0 ROLLBACK TRANSACTION;
        THROW;
    END CATCH
END
GO
