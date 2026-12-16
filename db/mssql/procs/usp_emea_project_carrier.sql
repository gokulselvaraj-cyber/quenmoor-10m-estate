-- dbo.usp_emea_project_carrier_close: emea project carrier for the nightly close
CREATE OR ALTER PROCEDURE dbo.usp_emea_project_carrier_close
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
           SET t.[SETTLEMENT_DATE] = CAST(SYSUTCDATETIME() AS DATE)
          FROM dbo.EMEA_PROJECT_CARRIER AS t
         WHERE t.[CARRIER_NO] = @CarrierNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 2
        UPDATE t
           SET t.[SURVEYOR_REF] = t.[SURVEYOR_REF]
          FROM dbo.EMEA_PROJECT_CARRIER AS t
         WHERE t.[CARRIER_NO] = @CarrierNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 3
        UPDATE t
           SET t.[UPDATED_TS] = SYSUTCDATETIME()
          FROM dbo.EMEA_PROJECT_CARRIER AS t
         WHERE t.[CARRIER_NO] = @CarrierNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 4
        UPDATE t
           SET t.[PORT_OF_LOADING] = t.[PORT_OF_LOADING]
          FROM dbo.EMEA_PROJECT_CARRIER AS t
         WHERE t.[CARRIER_NO] = @CarrierNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 5
        UPDATE t
           SET t.[CONTAINER_COUNT] = t.[CONTAINER_COUNT] + 1
          FROM dbo.EMEA_PROJECT_CARRIER AS t
         WHERE t.[CARRIER_NO] = @CarrierNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 6
        UPDATE t
           SET t.[APPROVED_FLAG] = 1
          FROM dbo.EMEA_PROJECT_CARRIER AS t
         WHERE t.[CARRIER_NO] = @CarrierNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 7
        UPDATE t
           SET t.[CANCELLED_FLAG] = 1
          FROM dbo.EMEA_PROJECT_CARRIER AS t
         WHERE t.[CARRIER_NO] = @CarrierNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 8
        UPDATE t
           SET t.[SETTLEMENT_DATE] = CAST(SYSUTCDATETIME() AS DATE)
          FROM dbo.EMEA_PROJECT_CARRIER AS t
         WHERE t.[CARRIER_NO] = @CarrierNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 9
        UPDATE t
           SET t.[SURVEYOR_REF] = t.[SURVEYOR_REF]
          FROM dbo.EMEA_PROJECT_CARRIER AS t
         WHERE t.[CARRIER_NO] = @CarrierNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 10
        UPDATE t
           SET t.[UPDATED_TS] = SYSUTCDATETIME()
          FROM dbo.EMEA_PROJECT_CARRIER AS t
         WHERE t.[CARRIER_NO] = @CarrierNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 11
        UPDATE t
           SET t.[PORT_OF_LOADING] = t.[PORT_OF_LOADING]
          FROM dbo.EMEA_PROJECT_CARRIER AS t
         WHERE t.[CARRIER_NO] = @CarrierNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 12
        UPDATE t
           SET t.[CONTAINER_COUNT] = t.[CONTAINER_COUNT] + 1
          FROM dbo.EMEA_PROJECT_CARRIER AS t
         WHERE t.[CARRIER_NO] = @CarrierNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 13
        UPDATE t
           SET t.[APPROVED_FLAG] = 1
          FROM dbo.EMEA_PROJECT_CARRIER AS t
         WHERE t.[CARRIER_NO] = @CarrierNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 14
        UPDATE t
           SET t.[CANCELLED_FLAG] = 1
          FROM dbo.EMEA_PROJECT_CARRIER AS t
         WHERE t.[CARRIER_NO] = @CarrierNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 15
        UPDATE t
           SET t.[SETTLEMENT_DATE] = CAST(SYSUTCDATETIME() AS DATE)
          FROM dbo.EMEA_PROJECT_CARRIER AS t
         WHERE t.[CARRIER_NO] = @CarrierNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 16
        UPDATE t
           SET t.[SURVEYOR_REF] = t.[SURVEYOR_REF]
          FROM dbo.EMEA_PROJECT_CARRIER AS t
         WHERE t.[CARRIER_NO] = @CarrierNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        INSERT INTO dbo.AUDIT_LOG (TABLE_NAME, KEY_VALUE, USER_ID, LOGGED_AT)
        VALUES (N'EMEA_PROJECT_CARRIER', @CarrierNo, @UserId, SYSUTCDATETIME());
        COMMIT TRANSACTION;
    END TRY
    BEGIN CATCH
        IF @@TRANCOUNT > 0 ROLLBACK TRANSACTION;
        THROW;
    END CATCH
END
GO
