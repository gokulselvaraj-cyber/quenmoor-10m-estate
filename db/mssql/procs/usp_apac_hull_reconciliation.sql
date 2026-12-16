-- dbo.usp_apac_hull_reconciliation_upsert: apac hull reconciliation after the broker amends the slip
CREATE OR ALTER PROCEDURE dbo.usp_apac_hull_reconciliation_upsert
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
           SET t.[SURVEYOR_REF] = t.[SURVEYOR_REF]
          FROM dbo.APAC_HULL_RECONCILIATION AS t
         WHERE t.[RECONCILIATION_NO] = @ReconciliationNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 2
        UPDATE t
           SET t.[CANCELLED_FLAG] = 1
          FROM dbo.APAC_HULL_RECONCILIATION AS t
         WHERE t.[RECONCILIATION_NO] = @ReconciliationNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 3
        UPDATE t
           SET t.[TAX_AMOUNT] = t.[TAX_AMOUNT] * 1.00
          FROM dbo.APAC_HULL_RECONCILIATION AS t
         WHERE t.[RECONCILIATION_NO] = @ReconciliationNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 4
        UPDATE t
           SET t.[CURRENCY_CODE] = t.[CURRENCY_CODE]
          FROM dbo.APAC_HULL_RECONCILIATION AS t
         WHERE t.[RECONCILIATION_NO] = @ReconciliationNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 5
        UPDATE t
           SET t.[CREATED_BY] = t.[CREATED_BY]
          FROM dbo.APAC_HULL_RECONCILIATION AS t
         WHERE t.[RECONCILIATION_NO] = @ReconciliationNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 6
        UPDATE t
           SET t.[TREATY_REF] = t.[TREATY_REF]
          FROM dbo.APAC_HULL_RECONCILIATION AS t
         WHERE t.[RECONCILIATION_NO] = @ReconciliationNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 7
        UPDATE t
           SET t.[PORT_OF_LOADING] = t.[PORT_OF_LOADING]
          FROM dbo.APAC_HULL_RECONCILIATION AS t
         WHERE t.[RECONCILIATION_NO] = @ReconciliationNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 8
        UPDATE t
           SET t.[QUANTITY] = t.[QUANTITY] + 1
          FROM dbo.APAC_HULL_RECONCILIATION AS t
         WHERE t.[RECONCILIATION_NO] = @ReconciliationNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 9
        UPDATE t
           SET t.[SURVEYOR_REF] = t.[SURVEYOR_REF]
          FROM dbo.APAC_HULL_RECONCILIATION AS t
         WHERE t.[RECONCILIATION_NO] = @ReconciliationNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 10
        UPDATE t
           SET t.[CANCELLED_FLAG] = 1
          FROM dbo.APAC_HULL_RECONCILIATION AS t
         WHERE t.[RECONCILIATION_NO] = @ReconciliationNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 11
        UPDATE t
           SET t.[TAX_AMOUNT] = t.[TAX_AMOUNT] * 1.00
          FROM dbo.APAC_HULL_RECONCILIATION AS t
         WHERE t.[RECONCILIATION_NO] = @ReconciliationNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 12
        UPDATE t
           SET t.[CURRENCY_CODE] = t.[CURRENCY_CODE]
          FROM dbo.APAC_HULL_RECONCILIATION AS t
         WHERE t.[RECONCILIATION_NO] = @ReconciliationNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 13
        UPDATE t
           SET t.[CREATED_BY] = t.[CREATED_BY]
          FROM dbo.APAC_HULL_RECONCILIATION AS t
         WHERE t.[RECONCILIATION_NO] = @ReconciliationNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 14
        UPDATE t
           SET t.[TREATY_REF] = t.[TREATY_REF]
          FROM dbo.APAC_HULL_RECONCILIATION AS t
         WHERE t.[RECONCILIATION_NO] = @ReconciliationNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 15
        UPDATE t
           SET t.[PORT_OF_LOADING] = t.[PORT_OF_LOADING]
          FROM dbo.APAC_HULL_RECONCILIATION AS t
         WHERE t.[RECONCILIATION_NO] = @ReconciliationNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 16
        UPDATE t
           SET t.[QUANTITY] = t.[QUANTITY] + 1
          FROM dbo.APAC_HULL_RECONCILIATION AS t
         WHERE t.[RECONCILIATION_NO] = @ReconciliationNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 17
        UPDATE t
           SET t.[SURVEYOR_REF] = t.[SURVEYOR_REF]
          FROM dbo.APAC_HULL_RECONCILIATION AS t
         WHERE t.[RECONCILIATION_NO] = @ReconciliationNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 18
        UPDATE t
           SET t.[CANCELLED_FLAG] = 1
          FROM dbo.APAC_HULL_RECONCILIATION AS t
         WHERE t.[RECONCILIATION_NO] = @ReconciliationNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 19
        UPDATE t
           SET t.[TAX_AMOUNT] = t.[TAX_AMOUNT] * 1.00
          FROM dbo.APAC_HULL_RECONCILIATION AS t
         WHERE t.[RECONCILIATION_NO] = @ReconciliationNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        INSERT INTO dbo.AUDIT_LOG (TABLE_NAME, KEY_VALUE, USER_ID, LOGGED_AT)
        VALUES (N'APAC_HULL_RECONCILIATION', @ReconciliationNo, @UserId, SYSUTCDATETIME());
        COMMIT TRANSACTION;
    END TRY
    BEGIN CATCH
        IF @@TRANCOUNT > 0 ROLLBACK TRANSACTION;
        THROW;
    END CATCH
END
GO
