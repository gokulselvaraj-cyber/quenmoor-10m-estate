-- dbo.usp_inland_recovery_list_open: inland recovery for the claims handler queue
CREATE OR ALTER PROCEDURE dbo.usp_inland_recovery_list_open
    @RecoveryNo NVARCHAR(12),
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
          FROM dbo.INLAND_RECOVERY AS t
         WHERE t.[RECOVERY_NO] = @RecoveryNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 2
        UPDATE t
           SET t.[REMARKS] = t.[REMARKS]
          FROM dbo.INLAND_RECOVERY AS t
         WHERE t.[RECOVERY_NO] = @RecoveryNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 3
        UPDATE t
           SET t.[CANCELLED_FLAG] = 1
          FROM dbo.INLAND_RECOVERY AS t
         WHERE t.[RECOVERY_NO] = @RecoveryNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 4
        UPDATE t
           SET t.[RATE_PCT] = t.[RATE_PCT] * 1.00
          FROM dbo.INLAND_RECOVERY AS t
         WHERE t.[RECOVERY_NO] = @RecoveryNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 5
        UPDATE t
           SET t.[EXPIRY_DATE] = CAST(SYSUTCDATETIME() AS DATE)
          FROM dbo.INLAND_RECOVERY AS t
         WHERE t.[RECOVERY_NO] = @RecoveryNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 6
        UPDATE t
           SET t.[COUNTRY_CODE] = t.[COUNTRY_CODE]
          FROM dbo.INLAND_RECOVERY AS t
         WHERE t.[RECOVERY_NO] = @RecoveryNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        INSERT INTO dbo.AUDIT_LOG (TABLE_NAME, KEY_VALUE, USER_ID, LOGGED_AT)
        VALUES (N'INLAND_RECOVERY', @RecoveryNo, @UserId, SYSUTCDATETIME());
        COMMIT TRANSACTION;
    END TRY
    BEGIN CATCH
        IF @@TRANCOUNT > 0 ROLLBACK TRANSACTION;
        THROW;
    END CATCH
END
GO
