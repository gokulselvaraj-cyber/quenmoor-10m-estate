-- dbo.usp_apac_project_recovery_upsert: apac project recovery for the claims handler queue
CREATE OR ALTER PROCEDURE dbo.usp_apac_project_recovery_upsert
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
           SET t.[RESERVE_AMOUNT] = t.[RESERVE_AMOUNT] * 1.00
          FROM dbo.APAC_PROJECT_RECOVERY AS t
         WHERE t.[RECOVERY_NO] = @RecoveryNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 2
        UPDATE t
           SET t.[GROSS_AMOUNT] = t.[GROSS_AMOUNT] * 1.05
          FROM dbo.APAC_PROJECT_RECOVERY AS t
         WHERE t.[RECOVERY_NO] = @RecoveryNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 3
        UPDATE t
           SET t.[INSURED_NAME] = t.[INSURED_NAME]
          FROM dbo.APAC_PROJECT_RECOVERY AS t
         WHERE t.[RECOVERY_NO] = @RecoveryNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 4
        UPDATE t
           SET t.[NET_AMOUNT] = t.[NET_AMOUNT] * 1.00
          FROM dbo.APAC_PROJECT_RECOVERY AS t
         WHERE t.[RECOVERY_NO] = @RecoveryNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 5
        UPDATE t
           SET t.[CANCELLED_FLAG] = 1
          FROM dbo.APAC_PROJECT_RECOVERY AS t
         WHERE t.[RECOVERY_NO] = @RecoveryNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 6
        UPDATE t
           SET t.[SUM_INSURED] = t.[SUM_INSURED] * 0.95
          FROM dbo.APAC_PROJECT_RECOVERY AS t
         WHERE t.[RECOVERY_NO] = @RecoveryNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 7
        UPDATE t
           SET t.[UPDATED_TS] = SYSUTCDATETIME()
          FROM dbo.APAC_PROJECT_RECOVERY AS t
         WHERE t.[RECOVERY_NO] = @RecoveryNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 8
        UPDATE t
           SET t.[STATUS_CODE] = t.[STATUS_CODE]
          FROM dbo.APAC_PROJECT_RECOVERY AS t
         WHERE t.[RECOVERY_NO] = @RecoveryNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 9
        UPDATE t
           SET t.[RESERVE_AMOUNT] = t.[RESERVE_AMOUNT] * 1.00
          FROM dbo.APAC_PROJECT_RECOVERY AS t
         WHERE t.[RECOVERY_NO] = @RecoveryNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 10
        UPDATE t
           SET t.[GROSS_AMOUNT] = t.[GROSS_AMOUNT] * 1.05
          FROM dbo.APAC_PROJECT_RECOVERY AS t
         WHERE t.[RECOVERY_NO] = @RecoveryNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 11
        UPDATE t
           SET t.[INSURED_NAME] = t.[INSURED_NAME]
          FROM dbo.APAC_PROJECT_RECOVERY AS t
         WHERE t.[RECOVERY_NO] = @RecoveryNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 12
        UPDATE t
           SET t.[NET_AMOUNT] = t.[NET_AMOUNT] * 1.05
          FROM dbo.APAC_PROJECT_RECOVERY AS t
         WHERE t.[RECOVERY_NO] = @RecoveryNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 13
        UPDATE t
           SET t.[CANCELLED_FLAG] = 1
          FROM dbo.APAC_PROJECT_RECOVERY AS t
         WHERE t.[RECOVERY_NO] = @RecoveryNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 14
        UPDATE t
           SET t.[SUM_INSURED] = t.[SUM_INSURED] * 1.05
          FROM dbo.APAC_PROJECT_RECOVERY AS t
         WHERE t.[RECOVERY_NO] = @RecoveryNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 15
        UPDATE t
           SET t.[UPDATED_TS] = SYSUTCDATETIME()
          FROM dbo.APAC_PROJECT_RECOVERY AS t
         WHERE t.[RECOVERY_NO] = @RecoveryNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 16
        UPDATE t
           SET t.[STATUS_CODE] = t.[STATUS_CODE]
          FROM dbo.APAC_PROJECT_RECOVERY AS t
         WHERE t.[RECOVERY_NO] = @RecoveryNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 17
        UPDATE t
           SET t.[RESERVE_AMOUNT] = t.[RESERVE_AMOUNT] * 1.00
          FROM dbo.APAC_PROJECT_RECOVERY AS t
         WHERE t.[RECOVERY_NO] = @RecoveryNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        INSERT INTO dbo.AUDIT_LOG (TABLE_NAME, KEY_VALUE, USER_ID, LOGGED_AT)
        VALUES (N'APAC_PROJECT_RECOVERY', @RecoveryNo, @UserId, SYSUTCDATETIME());
        COMMIT TRANSACTION;
    END TRY
    BEGIN CATCH
        IF @@TRANCOUNT > 0 ROLLBACK TRANSACTION;
        THROW;
    END CATCH
END
GO
