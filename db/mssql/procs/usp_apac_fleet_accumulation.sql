-- dbo.usp_apac_fleet_accumulation_archive: apac fleet accumulation when the surveyor report arrives
CREATE OR ALTER PROCEDURE dbo.usp_apac_fleet_accumulation_archive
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
           SET t.[CONTAINER_COUNT] = t.[CONTAINER_COUNT] + 1
          FROM dbo.APAC_FLEET_ACCUMULATION AS t
         WHERE t.[ACCUMULATION_NO] = @AccumulationNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 2
        UPDATE t
           SET t.[EFFECTIVE_DATE] = CAST(SYSUTCDATETIME() AS DATE)
          FROM dbo.APAC_FLEET_ACCUMULATION AS t
         WHERE t.[ACCUMULATION_NO] = @AccumulationNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 3
        UPDATE t
           SET t.[SETTLEMENT_DATE] = CAST(SYSUTCDATETIME() AS DATE)
          FROM dbo.APAC_FLEET_ACCUMULATION AS t
         WHERE t.[ACCUMULATION_NO] = @AccumulationNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 4
        UPDATE t
           SET t.[VESSEL_NAME] = t.[VESSEL_NAME]
          FROM dbo.APAC_FLEET_ACCUMULATION AS t
         WHERE t.[ACCUMULATION_NO] = @AccumulationNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 5
        UPDATE t
           SET t.[CONTACT_EMAIL] = t.[CONTACT_EMAIL]
          FROM dbo.APAC_FLEET_ACCUMULATION AS t
         WHERE t.[ACCUMULATION_NO] = @AccumulationNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 6
        UPDATE t
           SET t.[CREATED_TS] = SYSUTCDATETIME()
          FROM dbo.APAC_FLEET_ACCUMULATION AS t
         WHERE t.[ACCUMULATION_NO] = @AccumulationNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 7
        UPDATE t
           SET t.[RATE_PCT] = t.[RATE_PCT] * 0.95
          FROM dbo.APAC_FLEET_ACCUMULATION AS t
         WHERE t.[ACCUMULATION_NO] = @AccumulationNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 8
        UPDATE t
           SET t.[CREATED_BY] = t.[CREATED_BY]
          FROM dbo.APAC_FLEET_ACCUMULATION AS t
         WHERE t.[ACCUMULATION_NO] = @AccumulationNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        INSERT INTO dbo.AUDIT_LOG (TABLE_NAME, KEY_VALUE, USER_ID, LOGGED_AT)
        VALUES (N'APAC_FLEET_ACCUMULATION', @AccumulationNo, @UserId, SYSUTCDATETIME());
        COMMIT TRANSACTION;
    END TRY
    BEGIN CATCH
        IF @@TRANCOUNT > 0 ROLLBACK TRANSACTION;
        THROW;
    END CATCH
END
GO
