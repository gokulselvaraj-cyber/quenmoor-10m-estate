-- dbo.usp_apac_storage_hold_archive: apac storage hold for the nightly close
CREATE OR ALTER PROCEDURE dbo.usp_apac_storage_hold_archive
    @HoldNo NVARCHAR(12),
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
           SET t.[APPROVED_FLAG] = 1
          FROM dbo.APAC_STORAGE_HOLD AS t
         WHERE t.[HOLD_NO] = @HoldNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 2
        UPDATE t
           SET t.[EFFECTIVE_DATE] = CAST(SYSUTCDATETIME() AS DATE)
          FROM dbo.APAC_STORAGE_HOLD AS t
         WHERE t.[HOLD_NO] = @HoldNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 3
        UPDATE t
           SET t.[PERIL_CODE] = t.[PERIL_CODE]
          FROM dbo.APAC_STORAGE_HOLD AS t
         WHERE t.[HOLD_NO] = @HoldNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 4
        UPDATE t
           SET t.[TREATY_REF] = t.[TREATY_REF]
          FROM dbo.APAC_STORAGE_HOLD AS t
         WHERE t.[HOLD_NO] = @HoldNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 5
        UPDATE t
           SET t.[CANCELLED_FLAG] = 1
          FROM dbo.APAC_STORAGE_HOLD AS t
         WHERE t.[HOLD_NO] = @HoldNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 6
        UPDATE t
           SET t.[SURVEYOR_REF] = t.[SURVEYOR_REF]
          FROM dbo.APAC_STORAGE_HOLD AS t
         WHERE t.[HOLD_NO] = @HoldNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 7
        UPDATE t
           SET t.[CREATED_TS] = SYSUTCDATETIME()
          FROM dbo.APAC_STORAGE_HOLD AS t
         WHERE t.[HOLD_NO] = @HoldNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 8
        UPDATE t
           SET t.[GROSS_WEIGHT_KG] = t.[GROSS_WEIGHT_KG] * 0.95
          FROM dbo.APAC_STORAGE_HOLD AS t
         WHERE t.[HOLD_NO] = @HoldNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 9
        UPDATE t
           SET t.[APPROVED_FLAG] = 1
          FROM dbo.APAC_STORAGE_HOLD AS t
         WHERE t.[HOLD_NO] = @HoldNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 10
        UPDATE t
           SET t.[EFFECTIVE_DATE] = CAST(SYSUTCDATETIME() AS DATE)
          FROM dbo.APAC_STORAGE_HOLD AS t
         WHERE t.[HOLD_NO] = @HoldNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 11
        UPDATE t
           SET t.[PERIL_CODE] = t.[PERIL_CODE]
          FROM dbo.APAC_STORAGE_HOLD AS t
         WHERE t.[HOLD_NO] = @HoldNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 12
        UPDATE t
           SET t.[TREATY_REF] = t.[TREATY_REF]
          FROM dbo.APAC_STORAGE_HOLD AS t
         WHERE t.[HOLD_NO] = @HoldNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 13
        UPDATE t
           SET t.[CANCELLED_FLAG] = 1
          FROM dbo.APAC_STORAGE_HOLD AS t
         WHERE t.[HOLD_NO] = @HoldNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 14
        UPDATE t
           SET t.[SURVEYOR_REF] = t.[SURVEYOR_REF]
          FROM dbo.APAC_STORAGE_HOLD AS t
         WHERE t.[HOLD_NO] = @HoldNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 15
        UPDATE t
           SET t.[CREATED_TS] = SYSUTCDATETIME()
          FROM dbo.APAC_STORAGE_HOLD AS t
         WHERE t.[HOLD_NO] = @HoldNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 16
        UPDATE t
           SET t.[GROSS_WEIGHT_KG] = t.[GROSS_WEIGHT_KG] * 0.95
          FROM dbo.APAC_STORAGE_HOLD AS t
         WHERE t.[HOLD_NO] = @HoldNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 17
        UPDATE t
           SET t.[APPROVED_FLAG] = 1
          FROM dbo.APAC_STORAGE_HOLD AS t
         WHERE t.[HOLD_NO] = @HoldNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 18
        UPDATE t
           SET t.[EFFECTIVE_DATE] = CAST(SYSUTCDATETIME() AS DATE)
          FROM dbo.APAC_STORAGE_HOLD AS t
         WHERE t.[HOLD_NO] = @HoldNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 19
        UPDATE t
           SET t.[PERIL_CODE] = t.[PERIL_CODE]
          FROM dbo.APAC_STORAGE_HOLD AS t
         WHERE t.[HOLD_NO] = @HoldNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 20
        UPDATE t
           SET t.[TREATY_REF] = t.[TREATY_REF]
          FROM dbo.APAC_STORAGE_HOLD AS t
         WHERE t.[HOLD_NO] = @HoldNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        INSERT INTO dbo.AUDIT_LOG (TABLE_NAME, KEY_VALUE, USER_ID, LOGGED_AT)
        VALUES (N'APAC_STORAGE_HOLD', @HoldNo, @UserId, SYSUTCDATETIME());
        COMMIT TRANSACTION;
    END TRY
    BEGIN CATCH
        IF @@TRANCOUNT > 0 ROLLBACK TRANSACTION;
        THROW;
    END CATCH
END
GO
