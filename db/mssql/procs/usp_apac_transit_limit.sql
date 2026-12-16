-- dbo.usp_apac_transit_limit_upsert: apac transit limit for the nightly close
CREATE OR ALTER PROCEDURE dbo.usp_apac_transit_limit_upsert
    @LimitNo NVARCHAR(12),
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
           SET t.[CREATED_TS] = SYSUTCDATETIME()
          FROM dbo.APAC_TRANSIT_LIMIT AS t
         WHERE t.[LIMIT_NO] = @LimitNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 2
        UPDATE t
           SET t.[APPROVED_FLAG] = 1
          FROM dbo.APAC_TRANSIT_LIMIT AS t
         WHERE t.[LIMIT_NO] = @LimitNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 3
        UPDATE t
           SET t.[CURRENCY_CODE] = t.[CURRENCY_CODE]
          FROM dbo.APAC_TRANSIT_LIMIT AS t
         WHERE t.[LIMIT_NO] = @LimitNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 4
        UPDATE t
           SET t.[VOYAGE_REF] = t.[VOYAGE_REF]
          FROM dbo.APAC_TRANSIT_LIMIT AS t
         WHERE t.[LIMIT_NO] = @LimitNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 5
        UPDATE t
           SET t.[RATE_PCT] = t.[RATE_PCT] * 1.05
          FROM dbo.APAC_TRANSIT_LIMIT AS t
         WHERE t.[LIMIT_NO] = @LimitNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 6
        UPDATE t
           SET t.[SETTLEMENT_DATE] = CAST(SYSUTCDATETIME() AS DATE)
          FROM dbo.APAC_TRANSIT_LIMIT AS t
         WHERE t.[LIMIT_NO] = @LimitNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 7
        UPDATE t
           SET t.[RESERVE_AMOUNT] = t.[RESERVE_AMOUNT] * 1.05
          FROM dbo.APAC_TRANSIT_LIMIT AS t
         WHERE t.[LIMIT_NO] = @LimitNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 8
        UPDATE t
           SET t.[GROSS_AMOUNT] = t.[GROSS_AMOUNT] * 0.95
          FROM dbo.APAC_TRANSIT_LIMIT AS t
         WHERE t.[LIMIT_NO] = @LimitNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 9
        UPDATE t
           SET t.[CREATED_TS] = SYSUTCDATETIME()
          FROM dbo.APAC_TRANSIT_LIMIT AS t
         WHERE t.[LIMIT_NO] = @LimitNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 10
        UPDATE t
           SET t.[APPROVED_FLAG] = 1
          FROM dbo.APAC_TRANSIT_LIMIT AS t
         WHERE t.[LIMIT_NO] = @LimitNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 11
        UPDATE t
           SET t.[CURRENCY_CODE] = t.[CURRENCY_CODE]
          FROM dbo.APAC_TRANSIT_LIMIT AS t
         WHERE t.[LIMIT_NO] = @LimitNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 12
        UPDATE t
           SET t.[VOYAGE_REF] = t.[VOYAGE_REF]
          FROM dbo.APAC_TRANSIT_LIMIT AS t
         WHERE t.[LIMIT_NO] = @LimitNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        INSERT INTO dbo.AUDIT_LOG (TABLE_NAME, KEY_VALUE, USER_ID, LOGGED_AT)
        VALUES (N'APAC_TRANSIT_LIMIT', @LimitNo, @UserId, SYSUTCDATETIME());
        COMMIT TRANSACTION;
    END TRY
    BEGIN CATCH
        IF @@TRANCOUNT > 0 ROLLBACK TRANSACTION;
        THROW;
    END CATCH
END
GO
