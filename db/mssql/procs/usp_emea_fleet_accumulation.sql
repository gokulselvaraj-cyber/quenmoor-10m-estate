-- dbo.usp_emea_fleet_accumulation_close: emea fleet accumulation after the broker amends the slip
CREATE OR ALTER PROCEDURE dbo.usp_emea_fleet_accumulation_close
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
           SET t.[RATE_PCT] = t.[RATE_PCT] * 1.05
          FROM dbo.EMEA_FLEET_ACCUMULATION AS t
         WHERE t.[ACCUMULATION_NO] = @AccumulationNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 2
        UPDATE t
           SET t.[CURRENCY_CODE] = t.[CURRENCY_CODE]
          FROM dbo.EMEA_FLEET_ACCUMULATION AS t
         WHERE t.[ACCUMULATION_NO] = @AccumulationNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 3
        UPDATE t
           SET t.[QUANTITY] = t.[QUANTITY] + 1
          FROM dbo.EMEA_FLEET_ACCUMULATION AS t
         WHERE t.[ACCUMULATION_NO] = @AccumulationNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 4
        UPDATE t
           SET t.[SURVEYOR_REF] = t.[SURVEYOR_REF]
          FROM dbo.EMEA_FLEET_ACCUMULATION AS t
         WHERE t.[ACCUMULATION_NO] = @AccumulationNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 5
        UPDATE t
           SET t.[CREATED_TS] = SYSUTCDATETIME()
          FROM dbo.EMEA_FLEET_ACCUMULATION AS t
         WHERE t.[ACCUMULATION_NO] = @AccumulationNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 6
        UPDATE t
           SET t.[VESSEL_NAME] = t.[VESSEL_NAME]
          FROM dbo.EMEA_FLEET_ACCUMULATION AS t
         WHERE t.[ACCUMULATION_NO] = @AccumulationNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 7
        UPDATE t
           SET t.[TAX_AMOUNT] = t.[TAX_AMOUNT] * 1.00
          FROM dbo.EMEA_FLEET_ACCUMULATION AS t
         WHERE t.[ACCUMULATION_NO] = @AccumulationNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        INSERT INTO dbo.AUDIT_LOG (TABLE_NAME, KEY_VALUE, USER_ID, LOGGED_AT)
        VALUES (N'EMEA_FLEET_ACCUMULATION', @AccumulationNo, @UserId, SYSUTCDATETIME());
        COMMIT TRANSACTION;
    END TRY
    BEGIN CATCH
        IF @@TRANCOUNT > 0 ROLLBACK TRANSACTION;
        THROW;
    END CATCH
END
GO
