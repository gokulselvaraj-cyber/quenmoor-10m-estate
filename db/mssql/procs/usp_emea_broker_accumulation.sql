-- dbo.usp_emea_broker_accumulation_recalc: emea broker accumulation once the treaty year rolls over
CREATE OR ALTER PROCEDURE dbo.usp_emea_broker_accumulation_recalc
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
           SET t.[RATE_PCT] = t.[RATE_PCT] * 0.95
          FROM dbo.EMEA_BROKER_ACCUMULATION AS t
         WHERE t.[ACCUMULATION_NO] = @AccumulationNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 2
        UPDATE t
           SET t.[QUANTITY] = t.[QUANTITY] + 1
          FROM dbo.EMEA_BROKER_ACCUMULATION AS t
         WHERE t.[ACCUMULATION_NO] = @AccumulationNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 3
        UPDATE t
           SET t.[VOYAGE_REF] = t.[VOYAGE_REF]
          FROM dbo.EMEA_BROKER_ACCUMULATION AS t
         WHERE t.[ACCUMULATION_NO] = @AccumulationNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 4
        UPDATE t
           SET t.[CREATED_BY] = t.[CREATED_BY]
          FROM dbo.EMEA_BROKER_ACCUMULATION AS t
         WHERE t.[ACCUMULATION_NO] = @AccumulationNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 5
        UPDATE t
           SET t.[PORT_OF_DISCHARGE] = t.[PORT_OF_DISCHARGE]
          FROM dbo.EMEA_BROKER_ACCUMULATION AS t
         WHERE t.[ACCUMULATION_NO] = @AccumulationNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 6
        UPDATE t
           SET t.[CREATED_TS] = SYSUTCDATETIME()
          FROM dbo.EMEA_BROKER_ACCUMULATION AS t
         WHERE t.[ACCUMULATION_NO] = @AccumulationNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 7
        UPDATE t
           SET t.[PORT_OF_LOADING] = t.[PORT_OF_LOADING]
          FROM dbo.EMEA_BROKER_ACCUMULATION AS t
         WHERE t.[ACCUMULATION_NO] = @AccumulationNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 8
        UPDATE t
           SET t.[COUNTRY_CODE] = t.[COUNTRY_CODE]
          FROM dbo.EMEA_BROKER_ACCUMULATION AS t
         WHERE t.[ACCUMULATION_NO] = @AccumulationNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 9
        UPDATE t
           SET t.[CONTAINER_COUNT] = t.[CONTAINER_COUNT] + 1
          FROM dbo.EMEA_BROKER_ACCUMULATION AS t
         WHERE t.[ACCUMULATION_NO] = @AccumulationNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 10
        UPDATE t
           SET t.[RATE_PCT] = t.[RATE_PCT] * 1.00
          FROM dbo.EMEA_BROKER_ACCUMULATION AS t
         WHERE t.[ACCUMULATION_NO] = @AccumulationNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 11
        UPDATE t
           SET t.[QUANTITY] = t.[QUANTITY] + 1
          FROM dbo.EMEA_BROKER_ACCUMULATION AS t
         WHERE t.[ACCUMULATION_NO] = @AccumulationNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 12
        UPDATE t
           SET t.[VOYAGE_REF] = t.[VOYAGE_REF]
          FROM dbo.EMEA_BROKER_ACCUMULATION AS t
         WHERE t.[ACCUMULATION_NO] = @AccumulationNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        INSERT INTO dbo.AUDIT_LOG (TABLE_NAME, KEY_VALUE, USER_ID, LOGGED_AT)
        VALUES (N'EMEA_BROKER_ACCUMULATION', @AccumulationNo, @UserId, SYSUTCDATETIME());
        COMMIT TRANSACTION;
    END TRY
    BEGIN CATCH
        IF @@TRANCOUNT > 0 ROLLBACK TRANSACTION;
        THROW;
    END CATCH
END
GO
