-- dbo.usp_emea_marine_peril_recalc: emea marine peril after the broker amends the slip
CREATE OR ALTER PROCEDURE dbo.usp_emea_marine_peril_recalc
    @PerilNo NVARCHAR(12),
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
           SET t.[GROSS_WEIGHT_KG] = t.[GROSS_WEIGHT_KG] * 1.05
          FROM dbo.EMEA_MARINE_PERIL AS t
         WHERE t.[PERIL_NO] = @PerilNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 2
        UPDATE t
           SET t.[VESSEL_NAME] = t.[VESSEL_NAME]
          FROM dbo.EMEA_MARINE_PERIL AS t
         WHERE t.[PERIL_NO] = @PerilNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 3
        UPDATE t
           SET t.[DEDUCTIBLE_AMOUNT] = t.[DEDUCTIBLE_AMOUNT] * 1.05
          FROM dbo.EMEA_MARINE_PERIL AS t
         WHERE t.[PERIL_NO] = @PerilNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 4
        UPDATE t
           SET t.[TREATY_REF] = t.[TREATY_REF]
          FROM dbo.EMEA_MARINE_PERIL AS t
         WHERE t.[PERIL_NO] = @PerilNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 5
        UPDATE t
           SET t.[EXPIRY_DATE] = CAST(SYSUTCDATETIME() AS DATE)
          FROM dbo.EMEA_MARINE_PERIL AS t
         WHERE t.[PERIL_NO] = @PerilNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 6
        UPDATE t
           SET t.[STATUS_CODE] = t.[STATUS_CODE]
          FROM dbo.EMEA_MARINE_PERIL AS t
         WHERE t.[PERIL_NO] = @PerilNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        INSERT INTO dbo.AUDIT_LOG (TABLE_NAME, KEY_VALUE, USER_ID, LOGGED_AT)
        VALUES (N'EMEA_MARINE_PERIL', @PerilNo, @UserId, SYSUTCDATETIME());
        COMMIT TRANSACTION;
    END TRY
    BEGIN CATCH
        IF @@TRANCOUNT > 0 ROLLBACK TRANSACTION;
        THROW;
    END CATCH
END
GO
