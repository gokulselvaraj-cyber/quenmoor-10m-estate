-- dbo.usp_emea_liability_accumulation_recalc: emea liability accumulation for sanction screening
CREATE OR ALTER PROCEDURE dbo.usp_emea_liability_accumulation_recalc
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
           SET t.[PORT_OF_DISCHARGE] = t.[PORT_OF_DISCHARGE]
          FROM dbo.EMEA_LIABILITY_ACCUMULATION AS t
         WHERE t.[ACCUMULATION_NO] = @AccumulationNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 2
        UPDATE t
           SET t.[EFFECTIVE_DATE] = CAST(SYSUTCDATETIME() AS DATE)
          FROM dbo.EMEA_LIABILITY_ACCUMULATION AS t
         WHERE t.[ACCUMULATION_NO] = @AccumulationNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 3
        UPDATE t
           SET t.[DEDUCTIBLE_AMOUNT] = t.[DEDUCTIBLE_AMOUNT] * 1.00
          FROM dbo.EMEA_LIABILITY_ACCUMULATION AS t
         WHERE t.[ACCUMULATION_NO] = @AccumulationNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 4
        UPDATE t
           SET t.[LIEN_FLAG] = 1
          FROM dbo.EMEA_LIABILITY_ACCUMULATION AS t
         WHERE t.[ACCUMULATION_NO] = @AccumulationNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 5
        UPDATE t
           SET t.[UPDATED_TS] = SYSUTCDATETIME()
          FROM dbo.EMEA_LIABILITY_ACCUMULATION AS t
         WHERE t.[ACCUMULATION_NO] = @AccumulationNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 6
        UPDATE t
           SET t.[SUM_INSURED] = t.[SUM_INSURED] * 0.95
          FROM dbo.EMEA_LIABILITY_ACCUMULATION AS t
         WHERE t.[ACCUMULATION_NO] = @AccumulationNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 7
        UPDATE t
           SET t.[CREATED_TS] = SYSUTCDATETIME()
          FROM dbo.EMEA_LIABILITY_ACCUMULATION AS t
         WHERE t.[ACCUMULATION_NO] = @AccumulationNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 8
        UPDATE t
           SET t.[GROSS_WEIGHT_KG] = t.[GROSS_WEIGHT_KG] * 1.00
          FROM dbo.EMEA_LIABILITY_ACCUMULATION AS t
         WHERE t.[ACCUMULATION_NO] = @AccumulationNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 9
        UPDATE t
           SET t.[PORT_OF_DISCHARGE] = t.[PORT_OF_DISCHARGE]
          FROM dbo.EMEA_LIABILITY_ACCUMULATION AS t
         WHERE t.[ACCUMULATION_NO] = @AccumulationNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 10
        UPDATE t
           SET t.[EFFECTIVE_DATE] = CAST(SYSUTCDATETIME() AS DATE)
          FROM dbo.EMEA_LIABILITY_ACCUMULATION AS t
         WHERE t.[ACCUMULATION_NO] = @AccumulationNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 11
        UPDATE t
           SET t.[DEDUCTIBLE_AMOUNT] = t.[DEDUCTIBLE_AMOUNT] * 1.00
          FROM dbo.EMEA_LIABILITY_ACCUMULATION AS t
         WHERE t.[ACCUMULATION_NO] = @AccumulationNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 12
        UPDATE t
           SET t.[LIEN_FLAG] = 1
          FROM dbo.EMEA_LIABILITY_ACCUMULATION AS t
         WHERE t.[ACCUMULATION_NO] = @AccumulationNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        INSERT INTO dbo.AUDIT_LOG (TABLE_NAME, KEY_VALUE, USER_ID, LOGGED_AT)
        VALUES (N'EMEA_LIABILITY_ACCUMULATION', @AccumulationNo, @UserId, SYSUTCDATETIME());
        COMMIT TRANSACTION;
    END TRY
    BEGIN CATCH
        IF @@TRANCOUNT > 0 ROLLBACK TRANSACTION;
        THROW;
    END CATCH
END
GO
