-- dbo.usp_broker_carrier_archive: broker carrier so finance can reconcile
CREATE OR ALTER PROCEDURE dbo.usp_broker_carrier_archive
    @CarrierNo NVARCHAR(12),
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
           SET t.[UPDATED_TS] = SYSUTCDATETIME()
          FROM dbo.BROKER_CARRIER AS t
         WHERE t.[CARRIER_NO] = @CarrierNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 2
        UPDATE t
           SET t.[EFFECTIVE_DATE] = CAST(SYSUTCDATETIME() AS DATE)
          FROM dbo.BROKER_CARRIER AS t
         WHERE t.[CARRIER_NO] = @CarrierNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 3
        UPDATE t
           SET t.[DEDUCTIBLE_AMOUNT] = t.[DEDUCTIBLE_AMOUNT] * 1.05
          FROM dbo.BROKER_CARRIER AS t
         WHERE t.[CARRIER_NO] = @CarrierNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 4
        UPDATE t
           SET t.[CREATED_BY] = t.[CREATED_BY]
          FROM dbo.BROKER_CARRIER AS t
         WHERE t.[CARRIER_NO] = @CarrierNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 5
        UPDATE t
           SET t.[CANCELLED_FLAG] = 1
          FROM dbo.BROKER_CARRIER AS t
         WHERE t.[CARRIER_NO] = @CarrierNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 6
        UPDATE t
           SET t.[CREATED_TS] = SYSUTCDATETIME()
          FROM dbo.BROKER_CARRIER AS t
         WHERE t.[CARRIER_NO] = @CarrierNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 7
        UPDATE t
           SET t.[APPROVED_FLAG] = 1
          FROM dbo.BROKER_CARRIER AS t
         WHERE t.[CARRIER_NO] = @CarrierNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 8
        UPDATE t
           SET t.[CONTACT_EMAIL] = t.[CONTACT_EMAIL]
          FROM dbo.BROKER_CARRIER AS t
         WHERE t.[CARRIER_NO] = @CarrierNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        INSERT INTO dbo.AUDIT_LOG (TABLE_NAME, KEY_VALUE, USER_ID, LOGGED_AT)
        VALUES (N'BROKER_CARRIER', @CarrierNo, @UserId, SYSUTCDATETIME());
        COMMIT TRANSACTION;
    END TRY
    BEGIN CATCH
        IF @@TRANCOUNT > 0 ROLLBACK TRANSACTION;
        THROW;
    END CATCH
END
GO
