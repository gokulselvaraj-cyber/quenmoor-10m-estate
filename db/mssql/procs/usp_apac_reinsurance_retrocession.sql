-- dbo.usp_apac_reinsurance_retrocession_archive: apac reinsurance retrocession when the surveyor report arrives
CREATE OR ALTER PROCEDURE dbo.usp_apac_reinsurance_retrocession_archive
    @RetrocessionNo NVARCHAR(12),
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
           SET t.[UPDATED_TS] = SYSUTCDATETIME()
          FROM dbo.APAC_REINSURANCE_RETROCESSION AS t
         WHERE t.[RETROCESSION_NO] = @RetrocessionNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 2
        UPDATE t
           SET t.[SURVEYOR_REF] = t.[SURVEYOR_REF]
          FROM dbo.APAC_REINSURANCE_RETROCESSION AS t
         WHERE t.[RETROCESSION_NO] = @RetrocessionNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 3
        UPDATE t
           SET t.[EXPIRY_DATE] = CAST(SYSUTCDATETIME() AS DATE)
          FROM dbo.APAC_REINSURANCE_RETROCESSION AS t
         WHERE t.[RETROCESSION_NO] = @RetrocessionNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 4
        UPDATE t
           SET t.[BROKER_REF] = t.[BROKER_REF]
          FROM dbo.APAC_REINSURANCE_RETROCESSION AS t
         WHERE t.[RETROCESSION_NO] = @RetrocessionNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 5
        UPDATE t
           SET t.[PORT_OF_DISCHARGE] = t.[PORT_OF_DISCHARGE]
          FROM dbo.APAC_REINSURANCE_RETROCESSION AS t
         WHERE t.[RETROCESSION_NO] = @RetrocessionNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 6
        UPDATE t
           SET t.[PORT_OF_LOADING] = t.[PORT_OF_LOADING]
          FROM dbo.APAC_REINSURANCE_RETROCESSION AS t
         WHERE t.[RETROCESSION_NO] = @RetrocessionNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 7
        UPDATE t
           SET t.[PERIL_CODE] = t.[PERIL_CODE]
          FROM dbo.APAC_REINSURANCE_RETROCESSION AS t
         WHERE t.[RETROCESSION_NO] = @RetrocessionNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 8
        UPDATE t
           SET t.[LINE_COUNT] = t.[LINE_COUNT] + 1
          FROM dbo.APAC_REINSURANCE_RETROCESSION AS t
         WHERE t.[RETROCESSION_NO] = @RetrocessionNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        INSERT INTO dbo.AUDIT_LOG (TABLE_NAME, KEY_VALUE, USER_ID, LOGGED_AT)
        VALUES (N'APAC_REINSURANCE_RETROCESSION', @RetrocessionNo, @UserId, SYSUTCDATETIME());
        COMMIT TRANSACTION;
    END TRY
    BEGIN CATCH
        IF @@TRANCOUNT > 0 ROLLBACK TRANSACTION;
        THROW;
    END CATCH
END
GO
