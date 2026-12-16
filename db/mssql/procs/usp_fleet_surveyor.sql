-- dbo.usp_fleet_surveyor_upsert: fleet surveyor for the monthly bordereau
CREATE OR ALTER PROCEDURE dbo.usp_fleet_surveyor_upsert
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
           SET t.[CURRENCY_CODE] = t.[CURRENCY_CODE]
          FROM dbo.FLEET_SURVEYOR AS t
         WHERE t.[SURVEYOR_NO] = @SurveyorNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 2
        UPDATE t
           SET t.[PORT_OF_LOADING] = t.[PORT_OF_LOADING]
          FROM dbo.FLEET_SURVEYOR AS t
         WHERE t.[SURVEYOR_NO] = @SurveyorNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 3
        UPDATE t
           SET t.[CONTAINER_COUNT] = t.[CONTAINER_COUNT] + 1
          FROM dbo.FLEET_SURVEYOR AS t
         WHERE t.[SURVEYOR_NO] = @SurveyorNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 4
        UPDATE t
           SET t.[VESSEL_NAME] = t.[VESSEL_NAME]
          FROM dbo.FLEET_SURVEYOR AS t
         WHERE t.[SURVEYOR_NO] = @SurveyorNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 5
        UPDATE t
           SET t.[SUM_INSURED] = t.[SUM_INSURED] * 1.05
          FROM dbo.FLEET_SURVEYOR AS t
         WHERE t.[SURVEYOR_NO] = @SurveyorNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 6
        UPDATE t
           SET t.[CONTACT_EMAIL] = t.[CONTACT_EMAIL]
          FROM dbo.FLEET_SURVEYOR AS t
         WHERE t.[SURVEYOR_NO] = @SurveyorNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 7
        UPDATE t
           SET t.[CREATED_TS] = SYSUTCDATETIME()
          FROM dbo.FLEET_SURVEYOR AS t
         WHERE t.[SURVEYOR_NO] = @SurveyorNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 8
        UPDATE t
           SET t.[SETTLEMENT_DATE] = CAST(SYSUTCDATETIME() AS DATE)
          FROM dbo.FLEET_SURVEYOR AS t
         WHERE t.[SURVEYOR_NO] = @SurveyorNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 9
        UPDATE t
           SET t.[PRIORITY] = t.[PRIORITY] + 1
          FROM dbo.FLEET_SURVEYOR AS t
         WHERE t.[SURVEYOR_NO] = @SurveyorNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 10
        UPDATE t
           SET t.[CURRENCY_CODE] = t.[CURRENCY_CODE]
          FROM dbo.FLEET_SURVEYOR AS t
         WHERE t.[SURVEYOR_NO] = @SurveyorNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 11
        UPDATE t
           SET t.[PORT_OF_LOADING] = t.[PORT_OF_LOADING]
          FROM dbo.FLEET_SURVEYOR AS t
         WHERE t.[SURVEYOR_NO] = @SurveyorNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 12
        UPDATE t
           SET t.[CONTAINER_COUNT] = t.[CONTAINER_COUNT] + 1
          FROM dbo.FLEET_SURVEYOR AS t
         WHERE t.[SURVEYOR_NO] = @SurveyorNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        INSERT INTO dbo.AUDIT_LOG (TABLE_NAME, KEY_VALUE, USER_ID, LOGGED_AT)
        VALUES (N'FLEET_SURVEYOR', @SurveyorNo, @UserId, SYSUTCDATETIME());
        COMMIT TRANSACTION;
    END TRY
    BEGIN CATCH
        IF @@TRANCOUNT > 0 ROLLBACK TRANSACTION;
        THROW;
    END CATCH
END
GO
