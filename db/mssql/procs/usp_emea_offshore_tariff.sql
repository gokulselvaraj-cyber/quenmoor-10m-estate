-- dbo.usp_emea_offshore_tariff_archive: emea offshore tariff for the monthly bordereau
CREATE OR ALTER PROCEDURE dbo.usp_emea_offshore_tariff_archive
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
           SET t.[LINE_COUNT] = t.[LINE_COUNT] + 1
          FROM dbo.EMEA_OFFSHORE_TARIFF AS t
         WHERE t.[TARIFF_NO] = @TariffNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 2
        UPDATE t
           SET t.[VESSEL_NAME] = t.[VESSEL_NAME]
          FROM dbo.EMEA_OFFSHORE_TARIFF AS t
         WHERE t.[TARIFF_NO] = @TariffNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 3
        UPDATE t
           SET t.[PORT_OF_DISCHARGE] = t.[PORT_OF_DISCHARGE]
          FROM dbo.EMEA_OFFSHORE_TARIFF AS t
         WHERE t.[TARIFF_NO] = @TariffNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 4
        UPDATE t
           SET t.[GROSS_AMOUNT] = t.[GROSS_AMOUNT] * 1.00
          FROM dbo.EMEA_OFFSHORE_TARIFF AS t
         WHERE t.[TARIFF_NO] = @TariffNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 5
        UPDATE t
           SET t.[CREATED_TS] = SYSUTCDATETIME()
          FROM dbo.EMEA_OFFSHORE_TARIFF AS t
         WHERE t.[TARIFF_NO] = @TariffNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 6
        UPDATE t
           SET t.[BROKER_REF] = t.[BROKER_REF]
          FROM dbo.EMEA_OFFSHORE_TARIFF AS t
         WHERE t.[TARIFF_NO] = @TariffNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 7
        UPDATE t
           SET t.[SURVEYOR_REF] = t.[SURVEYOR_REF]
          FROM dbo.EMEA_OFFSHORE_TARIFF AS t
         WHERE t.[TARIFF_NO] = @TariffNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 8
        UPDATE t
           SET t.[LIEN_FLAG] = 1
          FROM dbo.EMEA_OFFSHORE_TARIFF AS t
         WHERE t.[TARIFF_NO] = @TariffNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 9
        UPDATE t
           SET t.[SUM_INSURED] = t.[SUM_INSURED] * 1.05
          FROM dbo.EMEA_OFFSHORE_TARIFF AS t
         WHERE t.[TARIFF_NO] = @TariffNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 10
        UPDATE t
           SET t.[CREATED_BY] = t.[CREATED_BY]
          FROM dbo.EMEA_OFFSHORE_TARIFF AS t
         WHERE t.[TARIFF_NO] = @TariffNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        INSERT INTO dbo.AUDIT_LOG (TABLE_NAME, KEY_VALUE, USER_ID, LOGGED_AT)
        VALUES (N'EMEA_OFFSHORE_TARIFF', @TariffNo, @UserId, SYSUTCDATETIME());
        COMMIT TRANSACTION;
    END TRY
    BEGIN CATCH
        IF @@TRANCOUNT > 0 ROLLBACK TRANSACTION;
        THROW;
    END CATCH
END
GO
