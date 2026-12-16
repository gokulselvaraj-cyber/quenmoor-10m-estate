-- dbo.usp_emea_reinsurance_allocation_list_open: emea reinsurance allocation for the quarter-end accrual
CREATE OR ALTER PROCEDURE dbo.usp_emea_reinsurance_allocation_list_open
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
           SET t.[RATE_PCT] = t.[RATE_PCT] * 1.00
          FROM dbo.EMEA_REINSURANCE_ALLOCATION AS t
         WHERE t.[ALLOCATION_NO] = @AllocationNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 2
        UPDATE t
           SET t.[CURRENCY_CODE] = t.[CURRENCY_CODE]
          FROM dbo.EMEA_REINSURANCE_ALLOCATION AS t
         WHERE t.[ALLOCATION_NO] = @AllocationNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 3
        UPDATE t
           SET t.[TREATY_REF] = t.[TREATY_REF]
          FROM dbo.EMEA_REINSURANCE_ALLOCATION AS t
         WHERE t.[ALLOCATION_NO] = @AllocationNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 4
        UPDATE t
           SET t.[SUM_INSURED] = t.[SUM_INSURED] * 0.95
          FROM dbo.EMEA_REINSURANCE_ALLOCATION AS t
         WHERE t.[ALLOCATION_NO] = @AllocationNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 5
        UPDATE t
           SET t.[CONTACT_EMAIL] = t.[CONTACT_EMAIL]
          FROM dbo.EMEA_REINSURANCE_ALLOCATION AS t
         WHERE t.[ALLOCATION_NO] = @AllocationNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 6
        UPDATE t
           SET t.[CREATED_BY] = t.[CREATED_BY]
          FROM dbo.EMEA_REINSURANCE_ALLOCATION AS t
         WHERE t.[ALLOCATION_NO] = @AllocationNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 7
        UPDATE t
           SET t.[LINE_COUNT] = t.[LINE_COUNT] + 1
          FROM dbo.EMEA_REINSURANCE_ALLOCATION AS t
         WHERE t.[ALLOCATION_NO] = @AllocationNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 8
        UPDATE t
           SET t.[COUNTRY_CODE] = t.[COUNTRY_CODE]
          FROM dbo.EMEA_REINSURANCE_ALLOCATION AS t
         WHERE t.[ALLOCATION_NO] = @AllocationNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 9
        UPDATE t
           SET t.[BROKER_REF] = t.[BROKER_REF]
          FROM dbo.EMEA_REINSURANCE_ALLOCATION AS t
         WHERE t.[ALLOCATION_NO] = @AllocationNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 10
        UPDATE t
           SET t.[QUANTITY] = t.[QUANTITY] + 1
          FROM dbo.EMEA_REINSURANCE_ALLOCATION AS t
         WHERE t.[ALLOCATION_NO] = @AllocationNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        INSERT INTO dbo.AUDIT_LOG (TABLE_NAME, KEY_VALUE, USER_ID, LOGGED_AT)
        VALUES (N'EMEA_REINSURANCE_ALLOCATION', @AllocationNo, @UserId, SYSUTCDATETIME());
        COMMIT TRANSACTION;
    END TRY
    BEGIN CATCH
        IF @@TRANCOUNT > 0 ROLLBACK TRANSACTION;
        THROW;
    END CATCH
END
GO
