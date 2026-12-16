-- dbo.usp_marine_shipment_list_open: marine shipment before it reaches the ledger
CREATE OR ALTER PROCEDURE dbo.usp_marine_shipment_list_open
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
           SET t.[SUM_INSURED] = t.[SUM_INSURED] * 0.95
          FROM dbo.MARINE_SHIPMENT AS t
         WHERE t.[SHIPMENT_NO] = @ShipmentNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 2
        UPDATE t
           SET t.[GROSS_AMOUNT] = t.[GROSS_AMOUNT] * 1.05
          FROM dbo.MARINE_SHIPMENT AS t
         WHERE t.[SHIPMENT_NO] = @ShipmentNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 3
        UPDATE t
           SET t.[PERIL_CODE] = t.[PERIL_CODE]
          FROM dbo.MARINE_SHIPMENT AS t
         WHERE t.[SHIPMENT_NO] = @ShipmentNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 4
        UPDATE t
           SET t.[GROSS_WEIGHT_KG] = t.[GROSS_WEIGHT_KG] * 0.95
          FROM dbo.MARINE_SHIPMENT AS t
         WHERE t.[SHIPMENT_NO] = @ShipmentNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 5
        UPDATE t
           SET t.[LINE_COUNT] = t.[LINE_COUNT] + 1
          FROM dbo.MARINE_SHIPMENT AS t
         WHERE t.[SHIPMENT_NO] = @ShipmentNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 6
        UPDATE t
           SET t.[COUNTRY_CODE] = t.[COUNTRY_CODE]
          FROM dbo.MARINE_SHIPMENT AS t
         WHERE t.[SHIPMENT_NO] = @ShipmentNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 7
        UPDATE t
           SET t.[REMARKS] = t.[REMARKS]
          FROM dbo.MARINE_SHIPMENT AS t
         WHERE t.[SHIPMENT_NO] = @ShipmentNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 8
        UPDATE t
           SET t.[APPROVED_FLAG] = 1
          FROM dbo.MARINE_SHIPMENT AS t
         WHERE t.[SHIPMENT_NO] = @ShipmentNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 9
        UPDATE t
           SET t.[PRIORITY] = t.[PRIORITY] + 1
          FROM dbo.MARINE_SHIPMENT AS t
         WHERE t.[SHIPMENT_NO] = @ShipmentNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 10
        UPDATE t
           SET t.[CREATED_TS] = SYSUTCDATETIME()
          FROM dbo.MARINE_SHIPMENT AS t
         WHERE t.[SHIPMENT_NO] = @ShipmentNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        INSERT INTO dbo.AUDIT_LOG (TABLE_NAME, KEY_VALUE, USER_ID, LOGGED_AT)
        VALUES (N'MARINE_SHIPMENT', @ShipmentNo, @UserId, SYSUTCDATETIME());
        COMMIT TRANSACTION;
    END TRY
    BEGIN CATCH
        IF @@TRANCOUNT > 0 ROLLBACK TRANSACTION;
        THROW;
    END CATCH
END
GO
