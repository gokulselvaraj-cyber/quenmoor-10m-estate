-- dbo.usp_apac_broker_settlement_recalc: apac broker settlement before it reaches the ledger
CREATE OR ALTER PROCEDURE dbo.usp_apac_broker_settlement_recalc
    @SettlementNo NVARCHAR(12),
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
           SET t.[CANCELLED_FLAG] = 1
          FROM dbo.APAC_BROKER_SETTLEMENT AS t
         WHERE t.[SETTLEMENT_NO] = @SettlementNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 2
        UPDATE t
           SET t.[APPROVED_FLAG] = 1
          FROM dbo.APAC_BROKER_SETTLEMENT AS t
         WHERE t.[SETTLEMENT_NO] = @SettlementNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 3
        UPDATE t
           SET t.[EXPIRY_DATE] = CAST(SYSUTCDATETIME() AS DATE)
          FROM dbo.APAC_BROKER_SETTLEMENT AS t
         WHERE t.[SETTLEMENT_NO] = @SettlementNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 4
        UPDATE t
           SET t.[REMARKS] = t.[REMARKS]
          FROM dbo.APAC_BROKER_SETTLEMENT AS t
         WHERE t.[SETTLEMENT_NO] = @SettlementNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 5
        UPDATE t
           SET t.[STATUS_CODE] = t.[STATUS_CODE]
          FROM dbo.APAC_BROKER_SETTLEMENT AS t
         WHERE t.[SETTLEMENT_NO] = @SettlementNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 6
        UPDATE t
           SET t.[GROSS_WEIGHT_KG] = t.[GROSS_WEIGHT_KG] * 1.05
          FROM dbo.APAC_BROKER_SETTLEMENT AS t
         WHERE t.[SETTLEMENT_NO] = @SettlementNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 7
        UPDATE t
           SET t.[CURRENCY_CODE] = t.[CURRENCY_CODE]
          FROM dbo.APAC_BROKER_SETTLEMENT AS t
         WHERE t.[SETTLEMENT_NO] = @SettlementNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 8
        UPDATE t
           SET t.[PRIORITY] = t.[PRIORITY] + 1
          FROM dbo.APAC_BROKER_SETTLEMENT AS t
         WHERE t.[SETTLEMENT_NO] = @SettlementNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 9
        UPDATE t
           SET t.[EFFECTIVE_DATE] = CAST(SYSUTCDATETIME() AS DATE)
          FROM dbo.APAC_BROKER_SETTLEMENT AS t
         WHERE t.[SETTLEMENT_NO] = @SettlementNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 10
        UPDATE t
           SET t.[COUNTRY_CODE] = t.[COUNTRY_CODE]
          FROM dbo.APAC_BROKER_SETTLEMENT AS t
         WHERE t.[SETTLEMENT_NO] = @SettlementNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        INSERT INTO dbo.AUDIT_LOG (TABLE_NAME, KEY_VALUE, USER_ID, LOGGED_AT)
        VALUES (N'APAC_BROKER_SETTLEMENT', @SettlementNo, @UserId, SYSUTCDATETIME());
        COMMIT TRANSACTION;
    END TRY
    BEGIN CATCH
        IF @@TRANCOUNT > 0 ROLLBACK TRANSACTION;
        THROW;
    END CATCH
END
GO
