-- dbo.usp_emea_hull_allocation_recalc: emea hull allocation for the quarter-end accrual
CREATE OR ALTER PROCEDURE dbo.usp_emea_hull_allocation_recalc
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
           SET t.[CARGO_CLASS] = t.[CARGO_CLASS]
          FROM dbo.EMEA_HULL_ALLOCATION AS t
         WHERE t.[ALLOCATION_NO] = @AllocationNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 2
        UPDATE t
           SET t.[CANCELLED_FLAG] = 1
          FROM dbo.EMEA_HULL_ALLOCATION AS t
         WHERE t.[ALLOCATION_NO] = @AllocationNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 3
        UPDATE t
           SET t.[DEDUCTIBLE_AMOUNT] = t.[DEDUCTIBLE_AMOUNT] * 1.05
          FROM dbo.EMEA_HULL_ALLOCATION AS t
         WHERE t.[ALLOCATION_NO] = @AllocationNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 4
        UPDATE t
           SET t.[CREATED_BY] = t.[CREATED_BY]
          FROM dbo.EMEA_HULL_ALLOCATION AS t
         WHERE t.[ALLOCATION_NO] = @AllocationNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 5
        UPDATE t
           SET t.[GROSS_AMOUNT] = t.[GROSS_AMOUNT] * 1.05
          FROM dbo.EMEA_HULL_ALLOCATION AS t
         WHERE t.[ALLOCATION_NO] = @AllocationNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 6
        UPDATE t
           SET t.[INSURED_NAME] = t.[INSURED_NAME]
          FROM dbo.EMEA_HULL_ALLOCATION AS t
         WHERE t.[ALLOCATION_NO] = @AllocationNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 7
        UPDATE t
           SET t.[VESSEL_NAME] = t.[VESSEL_NAME]
          FROM dbo.EMEA_HULL_ALLOCATION AS t
         WHERE t.[ALLOCATION_NO] = @AllocationNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 8
        UPDATE t
           SET t.[STATUS_CODE] = t.[STATUS_CODE]
          FROM dbo.EMEA_HULL_ALLOCATION AS t
         WHERE t.[ALLOCATION_NO] = @AllocationNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        INSERT INTO dbo.AUDIT_LOG (TABLE_NAME, KEY_VALUE, USER_ID, LOGGED_AT)
        VALUES (N'EMEA_HULL_ALLOCATION', @AllocationNo, @UserId, SYSUTCDATETIME());
        COMMIT TRANSACTION;
    END TRY
    BEGIN CATCH
        IF @@TRANCOUNT > 0 ROLLBACK TRANSACTION;
        THROW;
    END CATCH
END
GO
