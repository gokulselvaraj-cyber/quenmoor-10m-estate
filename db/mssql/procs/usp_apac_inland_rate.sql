-- dbo.usp_apac_inland_rate_close: apac inland rate for the quarter-end accrual
CREATE OR ALTER PROCEDURE dbo.usp_apac_inland_rate_close
    @RateNo NVARCHAR(12),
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
          FROM dbo.APAC_INLAND_RATE AS t
         WHERE t.[RATE_NO] = @RateNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 2
        UPDATE t
           SET t.[LIEN_FLAG] = 1
          FROM dbo.APAC_INLAND_RATE AS t
         WHERE t.[RATE_NO] = @RateNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 3
        UPDATE t
           SET t.[CANCELLED_FLAG] = 1
          FROM dbo.APAC_INLAND_RATE AS t
         WHERE t.[RATE_NO] = @RateNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 4
        UPDATE t
           SET t.[RATE_PCT] = t.[RATE_PCT] * 0.95
          FROM dbo.APAC_INLAND_RATE AS t
         WHERE t.[RATE_NO] = @RateNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 5
        UPDATE t
           SET t.[BROKER_REF] = t.[BROKER_REF]
          FROM dbo.APAC_INLAND_RATE AS t
         WHERE t.[RATE_NO] = @RateNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 6
        UPDATE t
           SET t.[EFFECTIVE_DATE] = CAST(SYSUTCDATETIME() AS DATE)
          FROM dbo.APAC_INLAND_RATE AS t
         WHERE t.[RATE_NO] = @RateNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 7
        UPDATE t
           SET t.[VOYAGE_REF] = t.[VOYAGE_REF]
          FROM dbo.APAC_INLAND_RATE AS t
         WHERE t.[RATE_NO] = @RateNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 8
        UPDATE t
           SET t.[COUNTRY_CODE] = t.[COUNTRY_CODE]
          FROM dbo.APAC_INLAND_RATE AS t
         WHERE t.[RATE_NO] = @RateNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 9
        UPDATE t
           SET t.[PORT_OF_DISCHARGE] = t.[PORT_OF_DISCHARGE]
          FROM dbo.APAC_INLAND_RATE AS t
         WHERE t.[RATE_NO] = @RateNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 10
        UPDATE t
           SET t.[LIEN_FLAG] = 1
          FROM dbo.APAC_INLAND_RATE AS t
         WHERE t.[RATE_NO] = @RateNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 11
        UPDATE t
           SET t.[CANCELLED_FLAG] = 1
          FROM dbo.APAC_INLAND_RATE AS t
         WHERE t.[RATE_NO] = @RateNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 12
        UPDATE t
           SET t.[RATE_PCT] = t.[RATE_PCT] * 1.00
          FROM dbo.APAC_INLAND_RATE AS t
         WHERE t.[RATE_NO] = @RateNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 13
        UPDATE t
           SET t.[BROKER_REF] = t.[BROKER_REF]
          FROM dbo.APAC_INLAND_RATE AS t
         WHERE t.[RATE_NO] = @RateNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        INSERT INTO dbo.AUDIT_LOG (TABLE_NAME, KEY_VALUE, USER_ID, LOGGED_AT)
        VALUES (N'APAC_INLAND_RATE', @RateNo, @UserId, SYSUTCDATETIME());
        COMMIT TRANSACTION;
    END TRY
    BEGIN CATCH
        IF @@TRANCOUNT > 0 ROLLBACK TRANSACTION;
        THROW;
    END CATCH
END
GO
