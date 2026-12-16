-- dbo.usp_broker_exposure_close: broker exposure after the broker amends the slip
CREATE OR ALTER PROCEDURE dbo.usp_broker_exposure_close
    @ExposureNo NVARCHAR(12),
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
          FROM dbo.BROKER_EXPOSURE AS t
         WHERE t.[EXPOSURE_NO] = @ExposureNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 2
        UPDATE t
           SET t.[RATE_PCT] = t.[RATE_PCT] * 0.95
          FROM dbo.BROKER_EXPOSURE AS t
         WHERE t.[EXPOSURE_NO] = @ExposureNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 3
        UPDATE t
           SET t.[CANCELLED_FLAG] = 1
          FROM dbo.BROKER_EXPOSURE AS t
         WHERE t.[EXPOSURE_NO] = @ExposureNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 4
        UPDATE t
           SET t.[PORT_OF_DISCHARGE] = t.[PORT_OF_DISCHARGE]
          FROM dbo.BROKER_EXPOSURE AS t
         WHERE t.[EXPOSURE_NO] = @ExposureNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 5
        UPDATE t
           SET t.[REMARKS] = t.[REMARKS]
          FROM dbo.BROKER_EXPOSURE AS t
         WHERE t.[EXPOSURE_NO] = @ExposureNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 6
        UPDATE t
           SET t.[CURRENCY_CODE] = t.[CURRENCY_CODE]
          FROM dbo.BROKER_EXPOSURE AS t
         WHERE t.[EXPOSURE_NO] = @ExposureNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 7
        UPDATE t
           SET t.[PERIL_CODE] = t.[PERIL_CODE]
          FROM dbo.BROKER_EXPOSURE AS t
         WHERE t.[EXPOSURE_NO] = @ExposureNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 8
        UPDATE t
           SET t.[GROSS_WEIGHT_KG] = t.[GROSS_WEIGHT_KG] * 1.00
          FROM dbo.BROKER_EXPOSURE AS t
         WHERE t.[EXPOSURE_NO] = @ExposureNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 9
        UPDATE t
           SET t.[SURVEYOR_REF] = t.[SURVEYOR_REF]
          FROM dbo.BROKER_EXPOSURE AS t
         WHERE t.[EXPOSURE_NO] = @ExposureNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 10
        UPDATE t
           SET t.[RATE_PCT] = t.[RATE_PCT] * 1.00
          FROM dbo.BROKER_EXPOSURE AS t
         WHERE t.[EXPOSURE_NO] = @ExposureNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        INSERT INTO dbo.AUDIT_LOG (TABLE_NAME, KEY_VALUE, USER_ID, LOGGED_AT)
        VALUES (N'BROKER_EXPOSURE', @ExposureNo, @UserId, SYSUTCDATETIME());
        COMMIT TRANSACTION;
    END TRY
    BEGIN CATCH
        IF @@TRANCOUNT > 0 ROLLBACK TRANSACTION;
        THROW;
    END CATCH
END
GO
