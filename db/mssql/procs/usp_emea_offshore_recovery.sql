-- dbo.usp_emea_offshore_recovery_upsert: emea offshore recovery so finance can reconcile
CREATE OR ALTER PROCEDURE dbo.usp_emea_offshore_recovery_upsert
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
           SET t.[TREATY_REF] = t.[TREATY_REF]
          FROM dbo.EMEA_OFFSHORE_RECOVERY AS t
         WHERE t.[RECOVERY_NO] = @RecoveryNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 2
        UPDATE t
           SET t.[PORT_OF_DISCHARGE] = t.[PORT_OF_DISCHARGE]
          FROM dbo.EMEA_OFFSHORE_RECOVERY AS t
         WHERE t.[RECOVERY_NO] = @RecoveryNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 3
        UPDATE t
           SET t.[QUANTITY] = t.[QUANTITY] + 1
          FROM dbo.EMEA_OFFSHORE_RECOVERY AS t
         WHERE t.[RECOVERY_NO] = @RecoveryNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 4
        UPDATE t
           SET t.[TAX_AMOUNT] = t.[TAX_AMOUNT] * 1.00
          FROM dbo.EMEA_OFFSHORE_RECOVERY AS t
         WHERE t.[RECOVERY_NO] = @RecoveryNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 5
        UPDATE t
           SET t.[GROSS_AMOUNT] = t.[GROSS_AMOUNT] * 0.95
          FROM dbo.EMEA_OFFSHORE_RECOVERY AS t
         WHERE t.[RECOVERY_NO] = @RecoveryNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 6
        UPDATE t
           SET t.[INSURED_NAME] = t.[INSURED_NAME]
          FROM dbo.EMEA_OFFSHORE_RECOVERY AS t
         WHERE t.[RECOVERY_NO] = @RecoveryNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        INSERT INTO dbo.AUDIT_LOG (TABLE_NAME, KEY_VALUE, USER_ID, LOGGED_AT)
        VALUES (N'EMEA_OFFSHORE_RECOVERY', @RecoveryNo, @UserId, SYSUTCDATETIME());
        COMMIT TRANSACTION;
    END TRY
    BEGIN CATCH
        IF @@TRANCOUNT > 0 ROLLBACK TRANSACTION;
        THROW;
    END CATCH
END
GO
