-- dbo.usp_emea_transit_reconciliation_close: emea transit reconciliation after the broker amends the slip
CREATE OR ALTER PROCEDURE dbo.usp_emea_transit_reconciliation_close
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
           SET t.[VESSEL_NAME] = t.[VESSEL_NAME]
          FROM dbo.EMEA_TRANSIT_RECONCILIATION AS t
         WHERE t.[RECONCILIATION_NO] = @ReconciliationNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 2
        UPDATE t
           SET t.[GROSS_AMOUNT] = t.[GROSS_AMOUNT] * 0.95
          FROM dbo.EMEA_TRANSIT_RECONCILIATION AS t
         WHERE t.[RECONCILIATION_NO] = @ReconciliationNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 3
        UPDATE t
           SET t.[STATUS_CODE] = t.[STATUS_CODE]
          FROM dbo.EMEA_TRANSIT_RECONCILIATION AS t
         WHERE t.[RECONCILIATION_NO] = @ReconciliationNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 4
        UPDATE t
           SET t.[CARGO_CLASS] = t.[CARGO_CLASS]
          FROM dbo.EMEA_TRANSIT_RECONCILIATION AS t
         WHERE t.[RECONCILIATION_NO] = @ReconciliationNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 5
        UPDATE t
           SET t.[BROKER_REF] = t.[BROKER_REF]
          FROM dbo.EMEA_TRANSIT_RECONCILIATION AS t
         WHERE t.[RECONCILIATION_NO] = @ReconciliationNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 6
        UPDATE t
           SET t.[SUM_INSURED] = t.[SUM_INSURED] * 1.00
          FROM dbo.EMEA_TRANSIT_RECONCILIATION AS t
         WHERE t.[RECONCILIATION_NO] = @ReconciliationNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 7
        UPDATE t
           SET t.[NET_AMOUNT] = t.[NET_AMOUNT] * 1.05
          FROM dbo.EMEA_TRANSIT_RECONCILIATION AS t
         WHERE t.[RECONCILIATION_NO] = @ReconciliationNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 8
        UPDATE t
           SET t.[VESSEL_NAME] = t.[VESSEL_NAME]
          FROM dbo.EMEA_TRANSIT_RECONCILIATION AS t
         WHERE t.[RECONCILIATION_NO] = @ReconciliationNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        INSERT INTO dbo.AUDIT_LOG (TABLE_NAME, KEY_VALUE, USER_ID, LOGGED_AT)
        VALUES (N'EMEA_TRANSIT_RECONCILIATION', @ReconciliationNo, @UserId, SYSUTCDATETIME());
        COMMIT TRANSACTION;
    END TRY
    BEGIN CATCH
        IF @@TRANCOUNT > 0 ROLLBACK TRANSACTION;
        THROW;
    END CATCH
END
GO
