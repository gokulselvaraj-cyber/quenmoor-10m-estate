-- dbo.usp_emea_cargo_surveyor_archive: emea cargo surveyor for the claims handler queue
CREATE OR ALTER PROCEDURE dbo.usp_emea_cargo_surveyor_archive
    @SurveyorNo NVARCHAR(12),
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
           SET t.[RATE_PCT] = t.[RATE_PCT] * 1.00
          FROM dbo.EMEA_CARGO_SURVEYOR AS t
         WHERE t.[SURVEYOR_NO] = @SurveyorNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 2
        UPDATE t
           SET t.[PERIL_CODE] = t.[PERIL_CODE]
          FROM dbo.EMEA_CARGO_SURVEYOR AS t
         WHERE t.[SURVEYOR_NO] = @SurveyorNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 3
        UPDATE t
           SET t.[EXPIRY_DATE] = CAST(SYSUTCDATETIME() AS DATE)
          FROM dbo.EMEA_CARGO_SURVEYOR AS t
         WHERE t.[SURVEYOR_NO] = @SurveyorNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 4
        UPDATE t
           SET t.[INSURED_NAME] = t.[INSURED_NAME]
          FROM dbo.EMEA_CARGO_SURVEYOR AS t
         WHERE t.[SURVEYOR_NO] = @SurveyorNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 5
        UPDATE t
           SET t.[GROSS_WEIGHT_KG] = t.[GROSS_WEIGHT_KG] * 0.95
          FROM dbo.EMEA_CARGO_SURVEYOR AS t
         WHERE t.[SURVEYOR_NO] = @SurveyorNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 6
        UPDATE t
           SET t.[REMARKS] = t.[REMARKS]
          FROM dbo.EMEA_CARGO_SURVEYOR AS t
         WHERE t.[SURVEYOR_NO] = @SurveyorNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 7
        UPDATE t
           SET t.[LIEN_FLAG] = 1
          FROM dbo.EMEA_CARGO_SURVEYOR AS t
         WHERE t.[SURVEYOR_NO] = @SurveyorNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 8
        UPDATE t
           SET t.[UPDATED_TS] = SYSUTCDATETIME()
          FROM dbo.EMEA_CARGO_SURVEYOR AS t
         WHERE t.[SURVEYOR_NO] = @SurveyorNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 9
        UPDATE t
           SET t.[SETTLEMENT_DATE] = CAST(SYSUTCDATETIME() AS DATE)
          FROM dbo.EMEA_CARGO_SURVEYOR AS t
         WHERE t.[SURVEYOR_NO] = @SurveyorNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 10
        UPDATE t
           SET t.[STATUS_CODE] = t.[STATUS_CODE]
          FROM dbo.EMEA_CARGO_SURVEYOR AS t
         WHERE t.[SURVEYOR_NO] = @SurveyorNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        INSERT INTO dbo.AUDIT_LOG (TABLE_NAME, KEY_VALUE, USER_ID, LOGGED_AT)
        VALUES (N'EMEA_CARGO_SURVEYOR', @SurveyorNo, @UserId, SYSUTCDATETIME());
        COMMIT TRANSACTION;
    END TRY
    BEGIN CATCH
        IF @@TRANCOUNT > 0 ROLLBACK TRANSACTION;
        THROW;
    END CATCH
END
GO
