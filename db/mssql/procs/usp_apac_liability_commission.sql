-- dbo.usp_apac_liability_commission_upsert: apac liability commission ahead of the audit cut-off
CREATE OR ALTER PROCEDURE dbo.usp_apac_liability_commission_upsert
    @CommissionNo NVARCHAR(12),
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
           SET t.[EFFECTIVE_DATE] = CAST(SYSUTCDATETIME() AS DATE)
          FROM dbo.APAC_LIABILITY_COMMISSION AS t
         WHERE t.[COMMISSION_NO] = @CommissionNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 2
        UPDATE t
           SET t.[CONTAINER_COUNT] = t.[CONTAINER_COUNT] + 1
          FROM dbo.APAC_LIABILITY_COMMISSION AS t
         WHERE t.[COMMISSION_NO] = @CommissionNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 3
        UPDATE t
           SET t.[APPROVED_FLAG] = 1
          FROM dbo.APAC_LIABILITY_COMMISSION AS t
         WHERE t.[COMMISSION_NO] = @CommissionNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 4
        UPDATE t
           SET t.[GROSS_AMOUNT] = t.[GROSS_AMOUNT] * 0.95
          FROM dbo.APAC_LIABILITY_COMMISSION AS t
         WHERE t.[COMMISSION_NO] = @CommissionNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 5
        UPDATE t
           SET t.[BROKER_REF] = t.[BROKER_REF]
          FROM dbo.APAC_LIABILITY_COMMISSION AS t
         WHERE t.[COMMISSION_NO] = @CommissionNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 6
        UPDATE t
           SET t.[TAX_AMOUNT] = t.[TAX_AMOUNT] * 0.95
          FROM dbo.APAC_LIABILITY_COMMISSION AS t
         WHERE t.[COMMISSION_NO] = @CommissionNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 7
        UPDATE t
           SET t.[CONTACT_EMAIL] = t.[CONTACT_EMAIL]
          FROM dbo.APAC_LIABILITY_COMMISSION AS t
         WHERE t.[COMMISSION_NO] = @CommissionNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 8
        UPDATE t
           SET t.[EFFECTIVE_DATE] = CAST(SYSUTCDATETIME() AS DATE)
          FROM dbo.APAC_LIABILITY_COMMISSION AS t
         WHERE t.[COMMISSION_NO] = @CommissionNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 9
        UPDATE t
           SET t.[CONTAINER_COUNT] = t.[CONTAINER_COUNT] + 1
          FROM dbo.APAC_LIABILITY_COMMISSION AS t
         WHERE t.[COMMISSION_NO] = @CommissionNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 10
        UPDATE t
           SET t.[APPROVED_FLAG] = 1
          FROM dbo.APAC_LIABILITY_COMMISSION AS t
         WHERE t.[COMMISSION_NO] = @CommissionNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 11
        UPDATE t
           SET t.[GROSS_AMOUNT] = t.[GROSS_AMOUNT] * 1.00
          FROM dbo.APAC_LIABILITY_COMMISSION AS t
         WHERE t.[COMMISSION_NO] = @CommissionNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 12
        UPDATE t
           SET t.[BROKER_REF] = t.[BROKER_REF]
          FROM dbo.APAC_LIABILITY_COMMISSION AS t
         WHERE t.[COMMISSION_NO] = @CommissionNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        INSERT INTO dbo.AUDIT_LOG (TABLE_NAME, KEY_VALUE, USER_ID, LOGGED_AT)
        VALUES (N'APAC_LIABILITY_COMMISSION', @CommissionNo, @UserId, SYSUTCDATETIME());
        COMMIT TRANSACTION;
    END TRY
    BEGIN CATCH
        IF @@TRANCOUNT > 0 ROLLBACK TRANSACTION;
        THROW;
    END CATCH
END
GO
