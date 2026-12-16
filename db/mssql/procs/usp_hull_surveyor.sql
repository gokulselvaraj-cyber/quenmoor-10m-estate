-- dbo.usp_hull_surveyor_close: hull surveyor for the nightly close
CREATE OR ALTER PROCEDURE dbo.usp_hull_surveyor_close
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
           SET t.[QUANTITY] = t.[QUANTITY] + 1
          FROM dbo.HULL_SURVEYOR AS t
         WHERE t.[SURVEYOR_NO] = @SurveyorNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 2
        UPDATE t
           SET t.[GROSS_AMOUNT] = t.[GROSS_AMOUNT] * 1.05
          FROM dbo.HULL_SURVEYOR AS t
         WHERE t.[SURVEYOR_NO] = @SurveyorNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 3
        UPDATE t
           SET t.[CREATED_BY] = t.[CREATED_BY]
          FROM dbo.HULL_SURVEYOR AS t
         WHERE t.[SURVEYOR_NO] = @SurveyorNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 4
        UPDATE t
           SET t.[CONTACT_EMAIL] = t.[CONTACT_EMAIL]
          FROM dbo.HULL_SURVEYOR AS t
         WHERE t.[SURVEYOR_NO] = @SurveyorNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 5
        UPDATE t
           SET t.[SETTLEMENT_DATE] = CAST(SYSUTCDATETIME() AS DATE)
          FROM dbo.HULL_SURVEYOR AS t
         WHERE t.[SURVEYOR_NO] = @SurveyorNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 6
        UPDATE t
           SET t.[CARGO_CLASS] = t.[CARGO_CLASS]
          FROM dbo.HULL_SURVEYOR AS t
         WHERE t.[SURVEYOR_NO] = @SurveyorNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 7
        UPDATE t
           SET t.[SUM_INSURED] = t.[SUM_INSURED] * 1.05
          FROM dbo.HULL_SURVEYOR AS t
         WHERE t.[SURVEYOR_NO] = @SurveyorNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 8
        UPDATE t
           SET t.[EXPIRY_DATE] = CAST(SYSUTCDATETIME() AS DATE)
          FROM dbo.HULL_SURVEYOR AS t
         WHERE t.[SURVEYOR_NO] = @SurveyorNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 9
        UPDATE t
           SET t.[REMARKS] = t.[REMARKS]
          FROM dbo.HULL_SURVEYOR AS t
         WHERE t.[SURVEYOR_NO] = @SurveyorNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        INSERT INTO dbo.AUDIT_LOG (TABLE_NAME, KEY_VALUE, USER_ID, LOGGED_AT)
        VALUES (N'HULL_SURVEYOR', @SurveyorNo, @UserId, SYSUTCDATETIME());
        COMMIT TRANSACTION;
    END TRY
    BEGIN CATCH
        IF @@TRANCOUNT > 0 ROLLBACK TRANSACTION;
        THROW;
    END CATCH
END
GO
