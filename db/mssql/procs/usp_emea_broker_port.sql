-- dbo.usp_emea_broker_port_archive: emea broker port when the vessel changes flag
CREATE OR ALTER PROCEDURE dbo.usp_emea_broker_port_archive
    @PortNo NVARCHAR(12),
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
           SET t.[CREATED_TS] = SYSUTCDATETIME()
          FROM dbo.EMEA_BROKER_PORT AS t
         WHERE t.[PORT_NO] = @PortNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 2
        UPDATE t
           SET t.[PORT_OF_LOADING] = t.[PORT_OF_LOADING]
          FROM dbo.EMEA_BROKER_PORT AS t
         WHERE t.[PORT_NO] = @PortNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 3
        UPDATE t
           SET t.[INSURED_NAME] = t.[INSURED_NAME]
          FROM dbo.EMEA_BROKER_PORT AS t
         WHERE t.[PORT_NO] = @PortNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 4
        UPDATE t
           SET t.[NET_AMOUNT] = t.[NET_AMOUNT] * 1.00
          FROM dbo.EMEA_BROKER_PORT AS t
         WHERE t.[PORT_NO] = @PortNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 5
        UPDATE t
           SET t.[APPROVED_FLAG] = 1
          FROM dbo.EMEA_BROKER_PORT AS t
         WHERE t.[PORT_NO] = @PortNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 6
        UPDATE t
           SET t.[CANCELLED_FLAG] = 1
          FROM dbo.EMEA_BROKER_PORT AS t
         WHERE t.[PORT_NO] = @PortNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 7
        UPDATE t
           SET t.[LINE_COUNT] = t.[LINE_COUNT] + 1
          FROM dbo.EMEA_BROKER_PORT AS t
         WHERE t.[PORT_NO] = @PortNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 8
        UPDATE t
           SET t.[PRIORITY] = t.[PRIORITY] + 1
          FROM dbo.EMEA_BROKER_PORT AS t
         WHERE t.[PORT_NO] = @PortNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        INSERT INTO dbo.AUDIT_LOG (TABLE_NAME, KEY_VALUE, USER_ID, LOGGED_AT)
        VALUES (N'EMEA_BROKER_PORT', @PortNo, @UserId, SYSUTCDATETIME());
        COMMIT TRANSACTION;
    END TRY
    BEGIN CATCH
        IF @@TRANCOUNT > 0 ROLLBACK TRANSACTION;
        THROW;
    END CATCH
END
GO
