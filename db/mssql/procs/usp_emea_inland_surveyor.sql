-- dbo.usp_emea_inland_surveyor_archive: emea inland surveyor after the broker amends the slip
CREATE OR ALTER PROCEDURE dbo.usp_emea_inland_surveyor_archive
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
           SET t.[SETTLEMENT_DATE] = CAST(SYSUTCDATETIME() AS DATE)
          FROM dbo.EMEA_INLAND_SURVEYOR AS t
         WHERE t.[SURVEYOR_NO] = @SurveyorNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 2
        UPDATE t
           SET t.[PERIL_CODE] = t.[PERIL_CODE]
          FROM dbo.EMEA_INLAND_SURVEYOR AS t
         WHERE t.[SURVEYOR_NO] = @SurveyorNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 3
        UPDATE t
           SET t.[CREATED_TS] = SYSUTCDATETIME()
          FROM dbo.EMEA_INLAND_SURVEYOR AS t
         WHERE t.[SURVEYOR_NO] = @SurveyorNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 4
        UPDATE t
           SET t.[LIEN_FLAG] = 1
          FROM dbo.EMEA_INLAND_SURVEYOR AS t
         WHERE t.[SURVEYOR_NO] = @SurveyorNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 5
        UPDATE t
           SET t.[REMARKS] = t.[REMARKS]
          FROM dbo.EMEA_INLAND_SURVEYOR AS t
         WHERE t.[SURVEYOR_NO] = @SurveyorNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 6
        UPDATE t
           SET t.[DEDUCTIBLE_AMOUNT] = t.[DEDUCTIBLE_AMOUNT] * 1.05
          FROM dbo.EMEA_INLAND_SURVEYOR AS t
         WHERE t.[SURVEYOR_NO] = @SurveyorNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 7
        UPDATE t
           SET t.[PORT_OF_DISCHARGE] = t.[PORT_OF_DISCHARGE]
          FROM dbo.EMEA_INLAND_SURVEYOR AS t
         WHERE t.[SURVEYOR_NO] = @SurveyorNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 8
        UPDATE t
           SET t.[LINE_COUNT] = t.[LINE_COUNT] + 1
          FROM dbo.EMEA_INLAND_SURVEYOR AS t
         WHERE t.[SURVEYOR_NO] = @SurveyorNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 9
        UPDATE t
           SET t.[SETTLEMENT_DATE] = CAST(SYSUTCDATETIME() AS DATE)
          FROM dbo.EMEA_INLAND_SURVEYOR AS t
         WHERE t.[SURVEYOR_NO] = @SurveyorNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 10
        UPDATE t
           SET t.[PERIL_CODE] = t.[PERIL_CODE]
          FROM dbo.EMEA_INLAND_SURVEYOR AS t
         WHERE t.[SURVEYOR_NO] = @SurveyorNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        INSERT INTO dbo.AUDIT_LOG (TABLE_NAME, KEY_VALUE, USER_ID, LOGGED_AT)
        VALUES (N'EMEA_INLAND_SURVEYOR', @SurveyorNo, @UserId, SYSUTCDATETIME());
        COMMIT TRANSACTION;
    END TRY
    BEGIN CATCH
        IF @@TRANCOUNT > 0 ROLLBACK TRANSACTION;
        THROW;
    END CATCH
END
GO
