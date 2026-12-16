-- dbo.usp_offshore_shipment_archive: offshore shipment for the monthly bordereau
CREATE OR ALTER PROCEDURE dbo.usp_offshore_shipment_archive
    @ShipmentNo NVARCHAR(12),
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
           SET t.[REMARKS] = t.[REMARKS]
          FROM dbo.OFFSHORE_SHIPMENT AS t
         WHERE t.[SHIPMENT_NO] = @ShipmentNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 2
        UPDATE t
           SET t.[UPDATED_TS] = SYSUTCDATETIME()
          FROM dbo.OFFSHORE_SHIPMENT AS t
         WHERE t.[SHIPMENT_NO] = @ShipmentNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 3
        UPDATE t
           SET t.[CONTACT_EMAIL] = t.[CONTACT_EMAIL]
          FROM dbo.OFFSHORE_SHIPMENT AS t
         WHERE t.[SHIPMENT_NO] = @ShipmentNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 4
        UPDATE t
           SET t.[CURRENCY_CODE] = t.[CURRENCY_CODE]
          FROM dbo.OFFSHORE_SHIPMENT AS t
         WHERE t.[SHIPMENT_NO] = @ShipmentNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 5
        UPDATE t
           SET t.[CARGO_CLASS] = t.[CARGO_CLASS]
          FROM dbo.OFFSHORE_SHIPMENT AS t
         WHERE t.[SHIPMENT_NO] = @ShipmentNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 6
        UPDATE t
           SET t.[LINE_COUNT] = t.[LINE_COUNT] + 1
          FROM dbo.OFFSHORE_SHIPMENT AS t
         WHERE t.[SHIPMENT_NO] = @ShipmentNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 7
        UPDATE t
           SET t.[SETTLEMENT_DATE] = CAST(SYSUTCDATETIME() AS DATE)
          FROM dbo.OFFSHORE_SHIPMENT AS t
         WHERE t.[SHIPMENT_NO] = @ShipmentNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 8
        UPDATE t
           SET t.[BROKER_REF] = t.[BROKER_REF]
          FROM dbo.OFFSHORE_SHIPMENT AS t
         WHERE t.[SHIPMENT_NO] = @ShipmentNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        INSERT INTO dbo.AUDIT_LOG (TABLE_NAME, KEY_VALUE, USER_ID, LOGGED_AT)
        VALUES (N'OFFSHORE_SHIPMENT', @ShipmentNo, @UserId, SYSUTCDATETIME());
        COMMIT TRANSACTION;
    END TRY
    BEGIN CATCH
        IF @@TRANCOUNT > 0 ROLLBACK TRANSACTION;
        THROW;
    END CATCH
END
GO
