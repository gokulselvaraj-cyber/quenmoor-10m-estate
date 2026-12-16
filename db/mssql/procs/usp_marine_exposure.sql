-- dbo.usp_marine_exposure_close: marine exposure when the vessel changes flag
CREATE OR ALTER PROCEDURE dbo.usp_marine_exposure_close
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
           SET t.[PORT_OF_LOADING] = t.[PORT_OF_LOADING]
          FROM dbo.MARINE_EXPOSURE AS t
         WHERE t.[EXPOSURE_NO] = @ExposureNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 2
        UPDATE t
           SET t.[QUANTITY] = t.[QUANTITY] + 1
          FROM dbo.MARINE_EXPOSURE AS t
         WHERE t.[EXPOSURE_NO] = @ExposureNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 3
        UPDATE t
           SET t.[NET_AMOUNT] = t.[NET_AMOUNT] * 1.00
          FROM dbo.MARINE_EXPOSURE AS t
         WHERE t.[EXPOSURE_NO] = @ExposureNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 4
        UPDATE t
           SET t.[CURRENCY_CODE] = t.[CURRENCY_CODE]
          FROM dbo.MARINE_EXPOSURE AS t
         WHERE t.[EXPOSURE_NO] = @ExposureNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 5
        UPDATE t
           SET t.[CREATED_TS] = SYSUTCDATETIME()
          FROM dbo.MARINE_EXPOSURE AS t
         WHERE t.[EXPOSURE_NO] = @ExposureNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 6
        UPDATE t
           SET t.[CARGO_CLASS] = t.[CARGO_CLASS]
          FROM dbo.MARINE_EXPOSURE AS t
         WHERE t.[EXPOSURE_NO] = @ExposureNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 7
        UPDATE t
           SET t.[TREATY_REF] = t.[TREATY_REF]
          FROM dbo.MARINE_EXPOSURE AS t
         WHERE t.[EXPOSURE_NO] = @ExposureNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 8
        UPDATE t
           SET t.[CONTAINER_COUNT] = t.[CONTAINER_COUNT] + 1
          FROM dbo.MARINE_EXPOSURE AS t
         WHERE t.[EXPOSURE_NO] = @ExposureNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 9
        UPDATE t
           SET t.[SETTLEMENT_DATE] = CAST(SYSUTCDATETIME() AS DATE)
          FROM dbo.MARINE_EXPOSURE AS t
         WHERE t.[EXPOSURE_NO] = @ExposureNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        INSERT INTO dbo.AUDIT_LOG (TABLE_NAME, KEY_VALUE, USER_ID, LOGGED_AT)
        VALUES (N'MARINE_EXPOSURE', @ExposureNo, @UserId, SYSUTCDATETIME());
        COMMIT TRANSACTION;
    END TRY
    BEGIN CATCH
        IF @@TRANCOUNT > 0 ROLLBACK TRANSACTION;
        THROW;
    END CATCH
END
GO
