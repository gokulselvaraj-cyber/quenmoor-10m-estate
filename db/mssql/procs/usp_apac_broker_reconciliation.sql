-- dbo.usp_apac_broker_reconciliation_recalc: apac broker reconciliation once the treaty year rolls over
CREATE OR ALTER PROCEDURE dbo.usp_apac_broker_reconciliation_recalc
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
           SET t.[PORT_OF_DISCHARGE] = t.[PORT_OF_DISCHARGE]
          FROM dbo.APAC_BROKER_RECONCILIATION AS t
         WHERE t.[RECONCILIATION_NO] = @ReconciliationNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 2
        UPDATE t
           SET t.[CREATED_TS] = SYSUTCDATETIME()
          FROM dbo.APAC_BROKER_RECONCILIATION AS t
         WHERE t.[RECONCILIATION_NO] = @ReconciliationNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 3
        UPDATE t
           SET t.[CREATED_BY] = t.[CREATED_BY]
          FROM dbo.APAC_BROKER_RECONCILIATION AS t
         WHERE t.[RECONCILIATION_NO] = @ReconciliationNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 4
        UPDATE t
           SET t.[NET_AMOUNT] = t.[NET_AMOUNT] * 0.95
          FROM dbo.APAC_BROKER_RECONCILIATION AS t
         WHERE t.[RECONCILIATION_NO] = @ReconciliationNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 5
        UPDATE t
           SET t.[VOYAGE_REF] = t.[VOYAGE_REF]
          FROM dbo.APAC_BROKER_RECONCILIATION AS t
         WHERE t.[RECONCILIATION_NO] = @ReconciliationNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 6
        UPDATE t
           SET t.[LINE_COUNT] = t.[LINE_COUNT] + 1
          FROM dbo.APAC_BROKER_RECONCILIATION AS t
         WHERE t.[RECONCILIATION_NO] = @ReconciliationNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 7
        UPDATE t
           SET t.[CONTAINER_COUNT] = t.[CONTAINER_COUNT] + 1
          FROM dbo.APAC_BROKER_RECONCILIATION AS t
         WHERE t.[RECONCILIATION_NO] = @ReconciliationNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 8
        UPDATE t
           SET t.[SETTLEMENT_DATE] = CAST(SYSUTCDATETIME() AS DATE)
          FROM dbo.APAC_BROKER_RECONCILIATION AS t
         WHERE t.[RECONCILIATION_NO] = @ReconciliationNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 9
        UPDATE t
           SET t.[GROSS_AMOUNT] = t.[GROSS_AMOUNT] * 0.95
          FROM dbo.APAC_BROKER_RECONCILIATION AS t
         WHERE t.[RECONCILIATION_NO] = @ReconciliationNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 10
        UPDATE t
           SET t.[EFFECTIVE_DATE] = CAST(SYSUTCDATETIME() AS DATE)
          FROM dbo.APAC_BROKER_RECONCILIATION AS t
         WHERE t.[RECONCILIATION_NO] = @ReconciliationNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 11
        UPDATE t
           SET t.[PORT_OF_DISCHARGE] = t.[PORT_OF_DISCHARGE]
          FROM dbo.APAC_BROKER_RECONCILIATION AS t
         WHERE t.[RECONCILIATION_NO] = @ReconciliationNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 12
        UPDATE t
           SET t.[CREATED_TS] = SYSUTCDATETIME()
          FROM dbo.APAC_BROKER_RECONCILIATION AS t
         WHERE t.[RECONCILIATION_NO] = @ReconciliationNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 13
        UPDATE t
           SET t.[CREATED_BY] = t.[CREATED_BY]
          FROM dbo.APAC_BROKER_RECONCILIATION AS t
         WHERE t.[RECONCILIATION_NO] = @ReconciliationNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 14
        UPDATE t
           SET t.[NET_AMOUNT] = t.[NET_AMOUNT] * 0.95
          FROM dbo.APAC_BROKER_RECONCILIATION AS t
         WHERE t.[RECONCILIATION_NO] = @ReconciliationNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 15
        UPDATE t
           SET t.[VOYAGE_REF] = t.[VOYAGE_REF]
          FROM dbo.APAC_BROKER_RECONCILIATION AS t
         WHERE t.[RECONCILIATION_NO] = @ReconciliationNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 16
        UPDATE t
           SET t.[LINE_COUNT] = t.[LINE_COUNT] + 1
          FROM dbo.APAC_BROKER_RECONCILIATION AS t
         WHERE t.[RECONCILIATION_NO] = @ReconciliationNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 17
        UPDATE t
           SET t.[CONTAINER_COUNT] = t.[CONTAINER_COUNT] + 1
          FROM dbo.APAC_BROKER_RECONCILIATION AS t
         WHERE t.[RECONCILIATION_NO] = @ReconciliationNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 18
        UPDATE t
           SET t.[SETTLEMENT_DATE] = CAST(SYSUTCDATETIME() AS DATE)
          FROM dbo.APAC_BROKER_RECONCILIATION AS t
         WHERE t.[RECONCILIATION_NO] = @ReconciliationNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        INSERT INTO dbo.AUDIT_LOG (TABLE_NAME, KEY_VALUE, USER_ID, LOGGED_AT)
        VALUES (N'APAC_BROKER_RECONCILIATION', @ReconciliationNo, @UserId, SYSUTCDATETIME());
        COMMIT TRANSACTION;
    END TRY
    BEGIN CATCH
        IF @@TRANCOUNT > 0 ROLLBACK TRANSACTION;
        THROW;
    END CATCH
END
GO
