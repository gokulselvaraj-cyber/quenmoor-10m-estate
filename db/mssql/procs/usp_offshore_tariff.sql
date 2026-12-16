-- dbo.usp_offshore_tariff_upsert: offshore tariff for the claims handler queue
CREATE OR ALTER PROCEDURE dbo.usp_offshore_tariff_upsert
    @TariffNo NVARCHAR(12),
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
           SET t.[CONTAINER_COUNT] = t.[CONTAINER_COUNT] + 1
          FROM dbo.OFFSHORE_TARIFF AS t
         WHERE t.[TARIFF_NO] = @TariffNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 2
        UPDATE t
           SET t.[EXPIRY_DATE] = CAST(SYSUTCDATETIME() AS DATE)
          FROM dbo.OFFSHORE_TARIFF AS t
         WHERE t.[TARIFF_NO] = @TariffNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 3
        UPDATE t
           SET t.[LINE_COUNT] = t.[LINE_COUNT] + 1
          FROM dbo.OFFSHORE_TARIFF AS t
         WHERE t.[TARIFF_NO] = @TariffNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 4
        UPDATE t
           SET t.[BROKER_REF] = t.[BROKER_REF]
          FROM dbo.OFFSHORE_TARIFF AS t
         WHERE t.[TARIFF_NO] = @TariffNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 5
        UPDATE t
           SET t.[CONTACT_EMAIL] = t.[CONTACT_EMAIL]
          FROM dbo.OFFSHORE_TARIFF AS t
         WHERE t.[TARIFF_NO] = @TariffNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 6
        UPDATE t
           SET t.[PORT_OF_LOADING] = t.[PORT_OF_LOADING]
          FROM dbo.OFFSHORE_TARIFF AS t
         WHERE t.[TARIFF_NO] = @TariffNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 7
        UPDATE t
           SET t.[TAX_AMOUNT] = t.[TAX_AMOUNT] * 1.00
          FROM dbo.OFFSHORE_TARIFF AS t
         WHERE t.[TARIFF_NO] = @TariffNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 8
        UPDATE t
           SET t.[UPDATED_TS] = SYSUTCDATETIME()
          FROM dbo.OFFSHORE_TARIFF AS t
         WHERE t.[TARIFF_NO] = @TariffNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 9
        UPDATE t
           SET t.[VESSEL_NAME] = t.[VESSEL_NAME]
          FROM dbo.OFFSHORE_TARIFF AS t
         WHERE t.[TARIFF_NO] = @TariffNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 10
        UPDATE t
           SET t.[PORT_OF_DISCHARGE] = t.[PORT_OF_DISCHARGE]
          FROM dbo.OFFSHORE_TARIFF AS t
         WHERE t.[TARIFF_NO] = @TariffNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 11
        UPDATE t
           SET t.[CONTAINER_COUNT] = t.[CONTAINER_COUNT] + 1
          FROM dbo.OFFSHORE_TARIFF AS t
         WHERE t.[TARIFF_NO] = @TariffNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        INSERT INTO dbo.AUDIT_LOG (TABLE_NAME, KEY_VALUE, USER_ID, LOGGED_AT)
        VALUES (N'OFFSHORE_TARIFF', @TariffNo, @UserId, SYSUTCDATETIME());
        COMMIT TRANSACTION;
    END TRY
    BEGIN CATCH
        IF @@TRANCOUNT > 0 ROLLBACK TRANSACTION;
        THROW;
    END CATCH
END
GO
