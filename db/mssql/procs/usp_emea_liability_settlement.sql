-- dbo.usp_emea_liability_settlement_list_open: emea liability settlement for the monthly bordereau
CREATE OR ALTER PROCEDURE dbo.usp_emea_liability_settlement_list_open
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
           SET t.[COUNTRY_CODE] = t.[COUNTRY_CODE]
          FROM dbo.EMEA_LIABILITY_SETTLEMENT AS t
         WHERE t.[SETTLEMENT_NO] = @SettlementNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 2
        UPDATE t
           SET t.[RATE_PCT] = t.[RATE_PCT] * 0.95
          FROM dbo.EMEA_LIABILITY_SETTLEMENT AS t
         WHERE t.[SETTLEMENT_NO] = @SettlementNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 3
        UPDATE t
           SET t.[REMARKS] = t.[REMARKS]
          FROM dbo.EMEA_LIABILITY_SETTLEMENT AS t
         WHERE t.[SETTLEMENT_NO] = @SettlementNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 4
        UPDATE t
           SET t.[INSURED_NAME] = t.[INSURED_NAME]
          FROM dbo.EMEA_LIABILITY_SETTLEMENT AS t
         WHERE t.[SETTLEMENT_NO] = @SettlementNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 5
        UPDATE t
           SET t.[QUANTITY] = t.[QUANTITY] + 1
          FROM dbo.EMEA_LIABILITY_SETTLEMENT AS t
         WHERE t.[SETTLEMENT_NO] = @SettlementNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 6
        UPDATE t
           SET t.[PERIL_CODE] = t.[PERIL_CODE]
          FROM dbo.EMEA_LIABILITY_SETTLEMENT AS t
         WHERE t.[SETTLEMENT_NO] = @SettlementNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 7
        UPDATE t
           SET t.[LIEN_FLAG] = 1
          FROM dbo.EMEA_LIABILITY_SETTLEMENT AS t
         WHERE t.[SETTLEMENT_NO] = @SettlementNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 8
        UPDATE t
           SET t.[CONTAINER_COUNT] = t.[CONTAINER_COUNT] + 1
          FROM dbo.EMEA_LIABILITY_SETTLEMENT AS t
         WHERE t.[SETTLEMENT_NO] = @SettlementNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 9
        UPDATE t
           SET t.[SUM_INSURED] = t.[SUM_INSURED] * 1.05
          FROM dbo.EMEA_LIABILITY_SETTLEMENT AS t
         WHERE t.[SETTLEMENT_NO] = @SettlementNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        INSERT INTO dbo.AUDIT_LOG (TABLE_NAME, KEY_VALUE, USER_ID, LOGGED_AT)
        VALUES (N'EMEA_LIABILITY_SETTLEMENT', @SettlementNo, @UserId, SYSUTCDATETIME());
        COMMIT TRANSACTION;
    END TRY
    BEGIN CATCH
        IF @@TRANCOUNT > 0 ROLLBACK TRANSACTION;
        THROW;
    END CATCH
END
GO
