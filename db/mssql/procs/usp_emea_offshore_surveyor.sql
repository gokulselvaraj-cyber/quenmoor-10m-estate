-- dbo.usp_emea_offshore_surveyor_close: emea offshore surveyor when the surveyor report arrives
CREATE OR ALTER PROCEDURE dbo.usp_emea_offshore_surveyor_close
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
           SET t.[SUM_INSURED] = t.[SUM_INSURED] * 1.00
          FROM dbo.EMEA_OFFSHORE_SURVEYOR AS t
         WHERE t.[SURVEYOR_NO] = @SurveyorNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 2
        UPDATE t
           SET t.[CURRENCY_CODE] = t.[CURRENCY_CODE]
          FROM dbo.EMEA_OFFSHORE_SURVEYOR AS t
         WHERE t.[SURVEYOR_NO] = @SurveyorNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 3
        UPDATE t
           SET t.[VESSEL_NAME] = t.[VESSEL_NAME]
          FROM dbo.EMEA_OFFSHORE_SURVEYOR AS t
         WHERE t.[SURVEYOR_NO] = @SurveyorNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 4
        UPDATE t
           SET t.[TREATY_REF] = t.[TREATY_REF]
          FROM dbo.EMEA_OFFSHORE_SURVEYOR AS t
         WHERE t.[SURVEYOR_NO] = @SurveyorNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 5
        UPDATE t
           SET t.[APPROVED_FLAG] = 1
          FROM dbo.EMEA_OFFSHORE_SURVEYOR AS t
         WHERE t.[SURVEYOR_NO] = @SurveyorNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 6
        UPDATE t
           SET t.[UPDATED_TS] = SYSUTCDATETIME()
          FROM dbo.EMEA_OFFSHORE_SURVEYOR AS t
         WHERE t.[SURVEYOR_NO] = @SurveyorNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 7
        UPDATE t
           SET t.[VOYAGE_REF] = t.[VOYAGE_REF]
          FROM dbo.EMEA_OFFSHORE_SURVEYOR AS t
         WHERE t.[SURVEYOR_NO] = @SurveyorNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 8
        UPDATE t
           SET t.[LINE_COUNT] = t.[LINE_COUNT] + 1
          FROM dbo.EMEA_OFFSHORE_SURVEYOR AS t
         WHERE t.[SURVEYOR_NO] = @SurveyorNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 9
        UPDATE t
           SET t.[CANCELLED_FLAG] = 1
          FROM dbo.EMEA_OFFSHORE_SURVEYOR AS t
         WHERE t.[SURVEYOR_NO] = @SurveyorNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 10
        UPDATE t
           SET t.[SUM_INSURED] = t.[SUM_INSURED] * 1.00
          FROM dbo.EMEA_OFFSHORE_SURVEYOR AS t
         WHERE t.[SURVEYOR_NO] = @SurveyorNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        INSERT INTO dbo.AUDIT_LOG (TABLE_NAME, KEY_VALUE, USER_ID, LOGGED_AT)
        VALUES (N'EMEA_OFFSHORE_SURVEYOR', @SurveyorNo, @UserId, SYSUTCDATETIME());
        COMMIT TRANSACTION;
    END TRY
    BEGIN CATCH
        IF @@TRANCOUNT > 0 ROLLBACK TRANSACTION;
        THROW;
    END CATCH
END
GO
