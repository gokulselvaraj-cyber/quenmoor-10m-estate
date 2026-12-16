-- dbo.usp_emea_hull_shipment_upsert: emea hull shipment when the vessel changes flag
CREATE OR ALTER PROCEDURE dbo.usp_emea_hull_shipment_upsert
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
           SET t.[GROSS_AMOUNT] = t.[GROSS_AMOUNT] * 1.05
          FROM dbo.EMEA_HULL_SHIPMENT AS t
         WHERE t.[SHIPMENT_NO] = @ShipmentNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 2
        UPDATE t
           SET t.[CONTAINER_COUNT] = t.[CONTAINER_COUNT] + 1
          FROM dbo.EMEA_HULL_SHIPMENT AS t
         WHERE t.[SHIPMENT_NO] = @ShipmentNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 3
        UPDATE t
           SET t.[LINE_COUNT] = t.[LINE_COUNT] + 1
          FROM dbo.EMEA_HULL_SHIPMENT AS t
         WHERE t.[SHIPMENT_NO] = @ShipmentNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 4
        UPDATE t
           SET t.[CURRENCY_CODE] = t.[CURRENCY_CODE]
          FROM dbo.EMEA_HULL_SHIPMENT AS t
         WHERE t.[SHIPMENT_NO] = @ShipmentNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 5
        UPDATE t
           SET t.[INSURED_NAME] = t.[INSURED_NAME]
          FROM dbo.EMEA_HULL_SHIPMENT AS t
         WHERE t.[SHIPMENT_NO] = @ShipmentNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 6
        UPDATE t
           SET t.[CONTACT_EMAIL] = t.[CONTACT_EMAIL]
          FROM dbo.EMEA_HULL_SHIPMENT AS t
         WHERE t.[SHIPMENT_NO] = @ShipmentNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 7
        UPDATE t
           SET t.[RESERVE_AMOUNT] = t.[RESERVE_AMOUNT] * 1.05
          FROM dbo.EMEA_HULL_SHIPMENT AS t
         WHERE t.[SHIPMENT_NO] = @ShipmentNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 8
        UPDATE t
           SET t.[PORT_OF_DISCHARGE] = t.[PORT_OF_DISCHARGE]
          FROM dbo.EMEA_HULL_SHIPMENT AS t
         WHERE t.[SHIPMENT_NO] = @ShipmentNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 9
        UPDATE t
           SET t.[CARGO_CLASS] = t.[CARGO_CLASS]
          FROM dbo.EMEA_HULL_SHIPMENT AS t
         WHERE t.[SHIPMENT_NO] = @ShipmentNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 10
        UPDATE t
           SET t.[GROSS_AMOUNT] = t.[GROSS_AMOUNT] * 1.05
          FROM dbo.EMEA_HULL_SHIPMENT AS t
         WHERE t.[SHIPMENT_NO] = @ShipmentNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 11
        UPDATE t
           SET t.[CONTAINER_COUNT] = t.[CONTAINER_COUNT] + 1
          FROM dbo.EMEA_HULL_SHIPMENT AS t
         WHERE t.[SHIPMENT_NO] = @ShipmentNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 12
        UPDATE t
           SET t.[LINE_COUNT] = t.[LINE_COUNT] + 1
          FROM dbo.EMEA_HULL_SHIPMENT AS t
         WHERE t.[SHIPMENT_NO] = @ShipmentNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 13
        UPDATE t
           SET t.[CURRENCY_CODE] = t.[CURRENCY_CODE]
          FROM dbo.EMEA_HULL_SHIPMENT AS t
         WHERE t.[SHIPMENT_NO] = @ShipmentNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 14
        UPDATE t
           SET t.[INSURED_NAME] = t.[INSURED_NAME]
          FROM dbo.EMEA_HULL_SHIPMENT AS t
         WHERE t.[SHIPMENT_NO] = @ShipmentNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        INSERT INTO dbo.AUDIT_LOG (TABLE_NAME, KEY_VALUE, USER_ID, LOGGED_AT)
        VALUES (N'EMEA_HULL_SHIPMENT', @ShipmentNo, @UserId, SYSUTCDATETIME());
        COMMIT TRANSACTION;
    END TRY
    BEGIN CATCH
        IF @@TRANCOUNT > 0 ROLLBACK TRANSACTION;
        THROW;
    END CATCH
END
GO
