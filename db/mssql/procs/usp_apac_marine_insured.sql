-- dbo.usp_apac_marine_insured_list_open: apac marine insured when the vessel changes flag
CREATE OR ALTER PROCEDURE dbo.usp_apac_marine_insured_list_open
    @InsuredNo NVARCHAR(12),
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
           SET t.[CURRENCY_CODE] = t.[CURRENCY_CODE]
          FROM dbo.APAC_MARINE_INSURED AS t
         WHERE t.[INSURED_NO] = @InsuredNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 2
        UPDATE t
           SET t.[QUANTITY] = t.[QUANTITY] + 1
          FROM dbo.APAC_MARINE_INSURED AS t
         WHERE t.[INSURED_NO] = @InsuredNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 3
        UPDATE t
           SET t.[SETTLEMENT_DATE] = CAST(SYSUTCDATETIME() AS DATE)
          FROM dbo.APAC_MARINE_INSURED AS t
         WHERE t.[INSURED_NO] = @InsuredNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 4
        UPDATE t
           SET t.[UPDATED_TS] = SYSUTCDATETIME()
          FROM dbo.APAC_MARINE_INSURED AS t
         WHERE t.[INSURED_NO] = @InsuredNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 5
        UPDATE t
           SET t.[VESSEL_NAME] = t.[VESSEL_NAME]
          FROM dbo.APAC_MARINE_INSURED AS t
         WHERE t.[INSURED_NO] = @InsuredNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 6
        UPDATE t
           SET t.[LINE_COUNT] = t.[LINE_COUNT] + 1
          FROM dbo.APAC_MARINE_INSURED AS t
         WHERE t.[INSURED_NO] = @InsuredNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 7
        UPDATE t
           SET t.[SURVEYOR_REF] = t.[SURVEYOR_REF]
          FROM dbo.APAC_MARINE_INSURED AS t
         WHERE t.[INSURED_NO] = @InsuredNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 8
        UPDATE t
           SET t.[CURRENCY_CODE] = t.[CURRENCY_CODE]
          FROM dbo.APAC_MARINE_INSURED AS t
         WHERE t.[INSURED_NO] = @InsuredNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 9
        UPDATE t
           SET t.[QUANTITY] = t.[QUANTITY] + 1
          FROM dbo.APAC_MARINE_INSURED AS t
         WHERE t.[INSURED_NO] = @InsuredNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 10
        UPDATE t
           SET t.[SETTLEMENT_DATE] = CAST(SYSUTCDATETIME() AS DATE)
          FROM dbo.APAC_MARINE_INSURED AS t
         WHERE t.[INSURED_NO] = @InsuredNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        INSERT INTO dbo.AUDIT_LOG (TABLE_NAME, KEY_VALUE, USER_ID, LOGGED_AT)
        VALUES (N'APAC_MARINE_INSURED', @InsuredNo, @UserId, SYSUTCDATETIME());
        COMMIT TRANSACTION;
    END TRY
    BEGIN CATCH
        IF @@TRANCOUNT > 0 ROLLBACK TRANSACTION;
        THROW;
    END CATCH
END
GO
