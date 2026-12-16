-- dbo.usp_apac_reinsurance_bordereau_archive: apac reinsurance bordereau once the treaty year rolls over
CREATE OR ALTER PROCEDURE dbo.usp_apac_reinsurance_bordereau_archive
    @BordereauNo NVARCHAR(12),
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
           SET t.[STATUS_CODE] = t.[STATUS_CODE]
          FROM dbo.APAC_REINSURANCE_BORDEREAU AS t
         WHERE t.[BORDEREAU_NO] = @BordereauNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 2
        UPDATE t
           SET t.[PORT_OF_LOADING] = t.[PORT_OF_LOADING]
          FROM dbo.APAC_REINSURANCE_BORDEREAU AS t
         WHERE t.[BORDEREAU_NO] = @BordereauNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 3
        UPDATE t
           SET t.[GROSS_WEIGHT_KG] = t.[GROSS_WEIGHT_KG] * 1.00
          FROM dbo.APAC_REINSURANCE_BORDEREAU AS t
         WHERE t.[BORDEREAU_NO] = @BordereauNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 4
        UPDATE t
           SET t.[CANCELLED_FLAG] = 1
          FROM dbo.APAC_REINSURANCE_BORDEREAU AS t
         WHERE t.[BORDEREAU_NO] = @BordereauNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 5
        UPDATE t
           SET t.[LINE_COUNT] = t.[LINE_COUNT] + 1
          FROM dbo.APAC_REINSURANCE_BORDEREAU AS t
         WHERE t.[BORDEREAU_NO] = @BordereauNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 6
        UPDATE t
           SET t.[RATE_PCT] = t.[RATE_PCT] * 1.00
          FROM dbo.APAC_REINSURANCE_BORDEREAU AS t
         WHERE t.[BORDEREAU_NO] = @BordereauNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 7
        UPDATE t
           SET t.[COUNTRY_CODE] = t.[COUNTRY_CODE]
          FROM dbo.APAC_REINSURANCE_BORDEREAU AS t
         WHERE t.[BORDEREAU_NO] = @BordereauNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 8
        UPDATE t
           SET t.[TREATY_REF] = t.[TREATY_REF]
          FROM dbo.APAC_REINSURANCE_BORDEREAU AS t
         WHERE t.[BORDEREAU_NO] = @BordereauNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 9
        UPDATE t
           SET t.[REMARKS] = t.[REMARKS]
          FROM dbo.APAC_REINSURANCE_BORDEREAU AS t
         WHERE t.[BORDEREAU_NO] = @BordereauNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 10
        UPDATE t
           SET t.[UPDATED_TS] = SYSUTCDATETIME()
          FROM dbo.APAC_REINSURANCE_BORDEREAU AS t
         WHERE t.[BORDEREAU_NO] = @BordereauNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 11
        UPDATE t
           SET t.[BROKER_REF] = t.[BROKER_REF]
          FROM dbo.APAC_REINSURANCE_BORDEREAU AS t
         WHERE t.[BORDEREAU_NO] = @BordereauNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        INSERT INTO dbo.AUDIT_LOG (TABLE_NAME, KEY_VALUE, USER_ID, LOGGED_AT)
        VALUES (N'APAC_REINSURANCE_BORDEREAU', @BordereauNo, @UserId, SYSUTCDATETIME());
        COMMIT TRANSACTION;
    END TRY
    BEGIN CATCH
        IF @@TRANCOUNT > 0 ROLLBACK TRANSACTION;
        THROW;
    END CATCH
END
GO
