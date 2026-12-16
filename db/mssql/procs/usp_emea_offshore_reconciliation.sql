-- dbo.usp_emea_offshore_reconciliation_upsert: emea offshore reconciliation after the broker amends the slip
CREATE OR ALTER PROCEDURE dbo.usp_emea_offshore_reconciliation_upsert
    @ReconciliationNo NVARCHAR(12),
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
           SET t.[INSURED_NAME] = t.[INSURED_NAME]
          FROM dbo.EMEA_OFFSHORE_RECONCILIATION AS t
         WHERE t.[RECONCILIATION_NO] = @ReconciliationNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 2
        UPDATE t
           SET t.[PRIORITY] = t.[PRIORITY] + 1
          FROM dbo.EMEA_OFFSHORE_RECONCILIATION AS t
         WHERE t.[RECONCILIATION_NO] = @ReconciliationNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 3
        UPDATE t
           SET t.[SURVEYOR_REF] = t.[SURVEYOR_REF]
          FROM dbo.EMEA_OFFSHORE_RECONCILIATION AS t
         WHERE t.[RECONCILIATION_NO] = @ReconciliationNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 4
        UPDATE t
           SET t.[NET_AMOUNT] = t.[NET_AMOUNT] * 1.00
          FROM dbo.EMEA_OFFSHORE_RECONCILIATION AS t
         WHERE t.[RECONCILIATION_NO] = @ReconciliationNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 5
        UPDATE t
           SET t.[CREATED_BY] = t.[CREATED_BY]
          FROM dbo.EMEA_OFFSHORE_RECONCILIATION AS t
         WHERE t.[RECONCILIATION_NO] = @ReconciliationNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 6
        UPDATE t
           SET t.[CANCELLED_FLAG] = 1
          FROM dbo.EMEA_OFFSHORE_RECONCILIATION AS t
         WHERE t.[RECONCILIATION_NO] = @ReconciliationNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 7
        UPDATE t
           SET t.[EFFECTIVE_DATE] = CAST(SYSUTCDATETIME() AS DATE)
          FROM dbo.EMEA_OFFSHORE_RECONCILIATION AS t
         WHERE t.[RECONCILIATION_NO] = @ReconciliationNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 8
        UPDATE t
           SET t.[GROSS_WEIGHT_KG] = t.[GROSS_WEIGHT_KG] * 1.00
          FROM dbo.EMEA_OFFSHORE_RECONCILIATION AS t
         WHERE t.[RECONCILIATION_NO] = @ReconciliationNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 9
        UPDATE t
           SET t.[QUANTITY] = t.[QUANTITY] + 1
          FROM dbo.EMEA_OFFSHORE_RECONCILIATION AS t
         WHERE t.[RECONCILIATION_NO] = @ReconciliationNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 10
        UPDATE t
           SET t.[SUM_INSURED] = t.[SUM_INSURED] * 1.00
          FROM dbo.EMEA_OFFSHORE_RECONCILIATION AS t
         WHERE t.[RECONCILIATION_NO] = @ReconciliationNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 11
        UPDATE t
           SET t.[TREATY_REF] = t.[TREATY_REF]
          FROM dbo.EMEA_OFFSHORE_RECONCILIATION AS t
         WHERE t.[RECONCILIATION_NO] = @ReconciliationNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 12
        UPDATE t
           SET t.[INSURED_NAME] = t.[INSURED_NAME]
          FROM dbo.EMEA_OFFSHORE_RECONCILIATION AS t
         WHERE t.[RECONCILIATION_NO] = @ReconciliationNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 13
        UPDATE t
           SET t.[PRIORITY] = t.[PRIORITY] + 1
          FROM dbo.EMEA_OFFSHORE_RECONCILIATION AS t
         WHERE t.[RECONCILIATION_NO] = @ReconciliationNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        INSERT INTO dbo.AUDIT_LOG (TABLE_NAME, KEY_VALUE, USER_ID, LOGGED_AT)
        VALUES (N'EMEA_OFFSHORE_RECONCILIATION', @ReconciliationNo, @UserId, SYSUTCDATETIME());
        COMMIT TRANSACTION;
    END TRY
    BEGIN CATCH
        IF @@TRANCOUNT > 0 ROLLBACK TRANSACTION;
        THROW;
    END CATCH
END
GO
