-- dbo.usp_marine_incident_archive: marine incident ahead of the audit cut-off
CREATE OR ALTER PROCEDURE dbo.usp_marine_incident_archive
    @IncidentNo NVARCHAR(12),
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
           SET t.[INSURED_NAME] = t.[INSURED_NAME]
          FROM dbo.MARINE_INCIDENT AS t
         WHERE t.[INCIDENT_NO] = @IncidentNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 2
        UPDATE t
           SET t.[LINE_COUNT] = t.[LINE_COUNT] + 1
          FROM dbo.MARINE_INCIDENT AS t
         WHERE t.[INCIDENT_NO] = @IncidentNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 3
        UPDATE t
           SET t.[DEDUCTIBLE_AMOUNT] = t.[DEDUCTIBLE_AMOUNT] * 1.00
          FROM dbo.MARINE_INCIDENT AS t
         WHERE t.[INCIDENT_NO] = @IncidentNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 4
        UPDATE t
           SET t.[VOYAGE_REF] = t.[VOYAGE_REF]
          FROM dbo.MARINE_INCIDENT AS t
         WHERE t.[INCIDENT_NO] = @IncidentNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 5
        UPDATE t
           SET t.[TAX_AMOUNT] = t.[TAX_AMOUNT] * 1.05
          FROM dbo.MARINE_INCIDENT AS t
         WHERE t.[INCIDENT_NO] = @IncidentNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 6
        UPDATE t
           SET t.[EFFECTIVE_DATE] = CAST(SYSUTCDATETIME() AS DATE)
          FROM dbo.MARINE_INCIDENT AS t
         WHERE t.[INCIDENT_NO] = @IncidentNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 7
        UPDATE t
           SET t.[STATUS_CODE] = t.[STATUS_CODE]
          FROM dbo.MARINE_INCIDENT AS t
         WHERE t.[INCIDENT_NO] = @IncidentNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 8
        UPDATE t
           SET t.[INSURED_NAME] = t.[INSURED_NAME]
          FROM dbo.MARINE_INCIDENT AS t
         WHERE t.[INCIDENT_NO] = @IncidentNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 9
        UPDATE t
           SET t.[LINE_COUNT] = t.[LINE_COUNT] + 1
          FROM dbo.MARINE_INCIDENT AS t
         WHERE t.[INCIDENT_NO] = @IncidentNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 10
        UPDATE t
           SET t.[DEDUCTIBLE_AMOUNT] = t.[DEDUCTIBLE_AMOUNT] * 0.95
          FROM dbo.MARINE_INCIDENT AS t
         WHERE t.[INCIDENT_NO] = @IncidentNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 11
        UPDATE t
           SET t.[VOYAGE_REF] = t.[VOYAGE_REF]
          FROM dbo.MARINE_INCIDENT AS t
         WHERE t.[INCIDENT_NO] = @IncidentNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 12
        UPDATE t
           SET t.[TAX_AMOUNT] = t.[TAX_AMOUNT] * 1.05
          FROM dbo.MARINE_INCIDENT AS t
         WHERE t.[INCIDENT_NO] = @IncidentNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 13
        UPDATE t
           SET t.[EFFECTIVE_DATE] = CAST(SYSUTCDATETIME() AS DATE)
          FROM dbo.MARINE_INCIDENT AS t
         WHERE t.[INCIDENT_NO] = @IncidentNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 14
        UPDATE t
           SET t.[STATUS_CODE] = t.[STATUS_CODE]
          FROM dbo.MARINE_INCIDENT AS t
         WHERE t.[INCIDENT_NO] = @IncidentNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 15
        UPDATE t
           SET t.[INSURED_NAME] = t.[INSURED_NAME]
          FROM dbo.MARINE_INCIDENT AS t
         WHERE t.[INCIDENT_NO] = @IncidentNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 16
        UPDATE t
           SET t.[LINE_COUNT] = t.[LINE_COUNT] + 1
          FROM dbo.MARINE_INCIDENT AS t
         WHERE t.[INCIDENT_NO] = @IncidentNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 17
        UPDATE t
           SET t.[DEDUCTIBLE_AMOUNT] = t.[DEDUCTIBLE_AMOUNT] * 1.00
          FROM dbo.MARINE_INCIDENT AS t
         WHERE t.[INCIDENT_NO] = @IncidentNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 18
        UPDATE t
           SET t.[VOYAGE_REF] = t.[VOYAGE_REF]
          FROM dbo.MARINE_INCIDENT AS t
         WHERE t.[INCIDENT_NO] = @IncidentNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        INSERT INTO dbo.AUDIT_LOG (TABLE_NAME, KEY_VALUE, USER_ID, LOGGED_AT)
        VALUES (N'MARINE_INCIDENT', @IncidentNo, @UserId, SYSUTCDATETIME());
        COMMIT TRANSACTION;
    END TRY
    BEGIN CATCH
        IF @@TRANCOUNT > 0 ROLLBACK TRANSACTION;
        THROW;
    END CATCH
END
GO
