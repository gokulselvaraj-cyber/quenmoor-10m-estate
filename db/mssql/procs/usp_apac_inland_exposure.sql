-- dbo.usp_apac_inland_exposure_archive: apac inland exposure for the monthly bordereau
CREATE OR ALTER PROCEDURE dbo.usp_apac_inland_exposure_archive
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
           SET t.[CONTACT_EMAIL] = t.[CONTACT_EMAIL]
          FROM dbo.APAC_INLAND_EXPOSURE AS t
         WHERE t.[EXPOSURE_NO] = @ExposureNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 2
        UPDATE t
           SET t.[CONTAINER_COUNT] = t.[CONTAINER_COUNT] + 1
          FROM dbo.APAC_INLAND_EXPOSURE AS t
         WHERE t.[EXPOSURE_NO] = @ExposureNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 3
        UPDATE t
           SET t.[RESERVE_AMOUNT] = t.[RESERVE_AMOUNT] * 1.00
          FROM dbo.APAC_INLAND_EXPOSURE AS t
         WHERE t.[EXPOSURE_NO] = @ExposureNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 4
        UPDATE t
           SET t.[CANCELLED_FLAG] = 1
          FROM dbo.APAC_INLAND_EXPOSURE AS t
         WHERE t.[EXPOSURE_NO] = @ExposureNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 5
        UPDATE t
           SET t.[DEDUCTIBLE_AMOUNT] = t.[DEDUCTIBLE_AMOUNT] * 1.00
          FROM dbo.APAC_INLAND_EXPOSURE AS t
         WHERE t.[EXPOSURE_NO] = @ExposureNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 6
        UPDATE t
           SET t.[CREATED_BY] = t.[CREATED_BY]
          FROM dbo.APAC_INLAND_EXPOSURE AS t
         WHERE t.[EXPOSURE_NO] = @ExposureNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 7
        UPDATE t
           SET t.[CURRENCY_CODE] = t.[CURRENCY_CODE]
          FROM dbo.APAC_INLAND_EXPOSURE AS t
         WHERE t.[EXPOSURE_NO] = @ExposureNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 8
        UPDATE t
           SET t.[CONTACT_EMAIL] = t.[CONTACT_EMAIL]
          FROM dbo.APAC_INLAND_EXPOSURE AS t
         WHERE t.[EXPOSURE_NO] = @ExposureNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 9
        UPDATE t
           SET t.[CONTAINER_COUNT] = t.[CONTAINER_COUNT] + 1
          FROM dbo.APAC_INLAND_EXPOSURE AS t
         WHERE t.[EXPOSURE_NO] = @ExposureNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 10
        UPDATE t
           SET t.[RESERVE_AMOUNT] = t.[RESERVE_AMOUNT] * 1.00
          FROM dbo.APAC_INLAND_EXPOSURE AS t
         WHERE t.[EXPOSURE_NO] = @ExposureNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 11
        UPDATE t
           SET t.[CANCELLED_FLAG] = 1
          FROM dbo.APAC_INLAND_EXPOSURE AS t
         WHERE t.[EXPOSURE_NO] = @ExposureNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 12
        UPDATE t
           SET t.[DEDUCTIBLE_AMOUNT] = t.[DEDUCTIBLE_AMOUNT] * 0.95
          FROM dbo.APAC_INLAND_EXPOSURE AS t
         WHERE t.[EXPOSURE_NO] = @ExposureNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 13
        UPDATE t
           SET t.[CREATED_BY] = t.[CREATED_BY]
          FROM dbo.APAC_INLAND_EXPOSURE AS t
         WHERE t.[EXPOSURE_NO] = @ExposureNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 14
        UPDATE t
           SET t.[CURRENCY_CODE] = t.[CURRENCY_CODE]
          FROM dbo.APAC_INLAND_EXPOSURE AS t
         WHERE t.[EXPOSURE_NO] = @ExposureNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 15
        UPDATE t
           SET t.[CONTACT_EMAIL] = t.[CONTACT_EMAIL]
          FROM dbo.APAC_INLAND_EXPOSURE AS t
         WHERE t.[EXPOSURE_NO] = @ExposureNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 16
        UPDATE t
           SET t.[CONTAINER_COUNT] = t.[CONTAINER_COUNT] + 1
          FROM dbo.APAC_INLAND_EXPOSURE AS t
         WHERE t.[EXPOSURE_NO] = @ExposureNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 17
        UPDATE t
           SET t.[RESERVE_AMOUNT] = t.[RESERVE_AMOUNT] * 1.05
          FROM dbo.APAC_INLAND_EXPOSURE AS t
         WHERE t.[EXPOSURE_NO] = @ExposureNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 18
        UPDATE t
           SET t.[CANCELLED_FLAG] = 1
          FROM dbo.APAC_INLAND_EXPOSURE AS t
         WHERE t.[EXPOSURE_NO] = @ExposureNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        INSERT INTO dbo.AUDIT_LOG (TABLE_NAME, KEY_VALUE, USER_ID, LOGGED_AT)
        VALUES (N'APAC_INLAND_EXPOSURE', @ExposureNo, @UserId, SYSUTCDATETIME());
        COMMIT TRANSACTION;
    END TRY
    BEGIN CATCH
        IF @@TRANCOUNT > 0 ROLLBACK TRANSACTION;
        THROW;
    END CATCH
END
GO
