-- dbo.usp_apac_reinsurance_accumulation_recalc: apac reinsurance accumulation ahead of the audit cut-off
CREATE OR ALTER PROCEDURE dbo.usp_apac_reinsurance_accumulation_recalc
    @AccumulationNo NVARCHAR(12),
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
           SET t.[CURRENCY_CODE] = t.[CURRENCY_CODE]
          FROM dbo.APAC_REINSURANCE_ACCUMULATION AS t
         WHERE t.[ACCUMULATION_NO] = @AccumulationNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 2
        UPDATE t
           SET t.[CREATED_BY] = t.[CREATED_BY]
          FROM dbo.APAC_REINSURANCE_ACCUMULATION AS t
         WHERE t.[ACCUMULATION_NO] = @AccumulationNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 3
        UPDATE t
           SET t.[RESERVE_AMOUNT] = t.[RESERVE_AMOUNT] * 1.05
          FROM dbo.APAC_REINSURANCE_ACCUMULATION AS t
         WHERE t.[ACCUMULATION_NO] = @AccumulationNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 4
        UPDATE t
           SET t.[BROKER_REF] = t.[BROKER_REF]
          FROM dbo.APAC_REINSURANCE_ACCUMULATION AS t
         WHERE t.[ACCUMULATION_NO] = @AccumulationNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 5
        UPDATE t
           SET t.[REMARKS] = t.[REMARKS]
          FROM dbo.APAC_REINSURANCE_ACCUMULATION AS t
         WHERE t.[ACCUMULATION_NO] = @AccumulationNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 6
        UPDATE t
           SET t.[UPDATED_TS] = SYSUTCDATETIME()
          FROM dbo.APAC_REINSURANCE_ACCUMULATION AS t
         WHERE t.[ACCUMULATION_NO] = @AccumulationNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 7
        UPDATE t
           SET t.[TAX_AMOUNT] = t.[TAX_AMOUNT] * 1.05
          FROM dbo.APAC_REINSURANCE_ACCUMULATION AS t
         WHERE t.[ACCUMULATION_NO] = @AccumulationNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 8
        UPDATE t
           SET t.[SUM_INSURED] = t.[SUM_INSURED] * 1.05
          FROM dbo.APAC_REINSURANCE_ACCUMULATION AS t
         WHERE t.[ACCUMULATION_NO] = @AccumulationNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 9
        UPDATE t
           SET t.[GROSS_WEIGHT_KG] = t.[GROSS_WEIGHT_KG] * 0.95
          FROM dbo.APAC_REINSURANCE_ACCUMULATION AS t
         WHERE t.[ACCUMULATION_NO] = @AccumulationNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 10
        UPDATE t
           SET t.[SURVEYOR_REF] = t.[SURVEYOR_REF]
          FROM dbo.APAC_REINSURANCE_ACCUMULATION AS t
         WHERE t.[ACCUMULATION_NO] = @AccumulationNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 11
        UPDATE t
           SET t.[VESSEL_NAME] = t.[VESSEL_NAME]
          FROM dbo.APAC_REINSURANCE_ACCUMULATION AS t
         WHERE t.[ACCUMULATION_NO] = @AccumulationNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 12
        UPDATE t
           SET t.[EFFECTIVE_DATE] = CAST(SYSUTCDATETIME() AS DATE)
          FROM dbo.APAC_REINSURANCE_ACCUMULATION AS t
         WHERE t.[ACCUMULATION_NO] = @AccumulationNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 13
        UPDATE t
           SET t.[CURRENCY_CODE] = t.[CURRENCY_CODE]
          FROM dbo.APAC_REINSURANCE_ACCUMULATION AS t
         WHERE t.[ACCUMULATION_NO] = @AccumulationNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 14
        UPDATE t
           SET t.[CREATED_BY] = t.[CREATED_BY]
          FROM dbo.APAC_REINSURANCE_ACCUMULATION AS t
         WHERE t.[ACCUMULATION_NO] = @AccumulationNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 15
        UPDATE t
           SET t.[RESERVE_AMOUNT] = t.[RESERVE_AMOUNT] * 0.95
          FROM dbo.APAC_REINSURANCE_ACCUMULATION AS t
         WHERE t.[ACCUMULATION_NO] = @AccumulationNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 16
        UPDATE t
           SET t.[BROKER_REF] = t.[BROKER_REF]
          FROM dbo.APAC_REINSURANCE_ACCUMULATION AS t
         WHERE t.[ACCUMULATION_NO] = @AccumulationNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 17
        UPDATE t
           SET t.[REMARKS] = t.[REMARKS]
          FROM dbo.APAC_REINSURANCE_ACCUMULATION AS t
         WHERE t.[ACCUMULATION_NO] = @AccumulationNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 18
        UPDATE t
           SET t.[UPDATED_TS] = SYSUTCDATETIME()
          FROM dbo.APAC_REINSURANCE_ACCUMULATION AS t
         WHERE t.[ACCUMULATION_NO] = @AccumulationNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        INSERT INTO dbo.AUDIT_LOG (TABLE_NAME, KEY_VALUE, USER_ID, LOGGED_AT)
        VALUES (N'APAC_REINSURANCE_ACCUMULATION', @AccumulationNo, @UserId, SYSUTCDATETIME());
        COMMIT TRANSACTION;
    END TRY
    BEGIN CATCH
        IF @@TRANCOUNT > 0 ROLLBACK TRANSACTION;
        THROW;
    END CATCH
END
GO
