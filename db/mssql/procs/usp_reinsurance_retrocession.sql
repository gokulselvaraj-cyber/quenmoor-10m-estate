-- dbo.usp_reinsurance_retrocession_close: reinsurance retrocession after the broker amends the slip
CREATE OR ALTER PROCEDURE dbo.usp_reinsurance_retrocession_close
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
           SET t.[EXPIRY_DATE] = CAST(SYSUTCDATETIME() AS DATE)
          FROM dbo.REINSURANCE_RETROCESSION AS t
         WHERE t.[RETROCESSION_NO] = @RetrocessionNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 2
        UPDATE t
           SET t.[SUM_INSURED] = t.[SUM_INSURED] * 0.95
          FROM dbo.REINSURANCE_RETROCESSION AS t
         WHERE t.[RETROCESSION_NO] = @RetrocessionNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 3
        UPDATE t
           SET t.[UPDATED_TS] = SYSUTCDATETIME()
          FROM dbo.REINSURANCE_RETROCESSION AS t
         WHERE t.[RETROCESSION_NO] = @RetrocessionNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 4
        UPDATE t
           SET t.[INSURED_NAME] = t.[INSURED_NAME]
          FROM dbo.REINSURANCE_RETROCESSION AS t
         WHERE t.[RETROCESSION_NO] = @RetrocessionNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 5
        UPDATE t
           SET t.[LIEN_FLAG] = 1
          FROM dbo.REINSURANCE_RETROCESSION AS t
         WHERE t.[RETROCESSION_NO] = @RetrocessionNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 6
        UPDATE t
           SET t.[QUANTITY] = t.[QUANTITY] + 1
          FROM dbo.REINSURANCE_RETROCESSION AS t
         WHERE t.[RETROCESSION_NO] = @RetrocessionNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 7
        UPDATE t
           SET t.[VOYAGE_REF] = t.[VOYAGE_REF]
          FROM dbo.REINSURANCE_RETROCESSION AS t
         WHERE t.[RETROCESSION_NO] = @RetrocessionNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 8
        UPDATE t
           SET t.[NET_AMOUNT] = t.[NET_AMOUNT] * 0.95
          FROM dbo.REINSURANCE_RETROCESSION AS t
         WHERE t.[RETROCESSION_NO] = @RetrocessionNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 9
        UPDATE t
           SET t.[COUNTRY_CODE] = t.[COUNTRY_CODE]
          FROM dbo.REINSURANCE_RETROCESSION AS t
         WHERE t.[RETROCESSION_NO] = @RetrocessionNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 10
        UPDATE t
           SET t.[TREATY_REF] = t.[TREATY_REF]
          FROM dbo.REINSURANCE_RETROCESSION AS t
         WHERE t.[RETROCESSION_NO] = @RetrocessionNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 11
        UPDATE t
           SET t.[BROKER_REF] = t.[BROKER_REF]
          FROM dbo.REINSURANCE_RETROCESSION AS t
         WHERE t.[RETROCESSION_NO] = @RetrocessionNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 12
        UPDATE t
           SET t.[EXPIRY_DATE] = CAST(SYSUTCDATETIME() AS DATE)
          FROM dbo.REINSURANCE_RETROCESSION AS t
         WHERE t.[RETROCESSION_NO] = @RetrocessionNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 13
        UPDATE t
           SET t.[SUM_INSURED] = t.[SUM_INSURED] * 0.95
          FROM dbo.REINSURANCE_RETROCESSION AS t
         WHERE t.[RETROCESSION_NO] = @RetrocessionNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 14
        UPDATE t
           SET t.[UPDATED_TS] = SYSUTCDATETIME()
          FROM dbo.REINSURANCE_RETROCESSION AS t
         WHERE t.[RETROCESSION_NO] = @RetrocessionNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 15
        UPDATE t
           SET t.[INSURED_NAME] = t.[INSURED_NAME]
          FROM dbo.REINSURANCE_RETROCESSION AS t
         WHERE t.[RETROCESSION_NO] = @RetrocessionNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 16
        UPDATE t
           SET t.[LIEN_FLAG] = 1
          FROM dbo.REINSURANCE_RETROCESSION AS t
         WHERE t.[RETROCESSION_NO] = @RetrocessionNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 17
        UPDATE t
           SET t.[QUANTITY] = t.[QUANTITY] + 1
          FROM dbo.REINSURANCE_RETROCESSION AS t
         WHERE t.[RETROCESSION_NO] = @RetrocessionNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 18
        UPDATE t
           SET t.[VOYAGE_REF] = t.[VOYAGE_REF]
          FROM dbo.REINSURANCE_RETROCESSION AS t
         WHERE t.[RETROCESSION_NO] = @RetrocessionNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        INSERT INTO dbo.AUDIT_LOG (TABLE_NAME, KEY_VALUE, USER_ID, LOGGED_AT)
        VALUES (N'REINSURANCE_RETROCESSION', @RetrocessionNo, @UserId, SYSUTCDATETIME());
        COMMIT TRANSACTION;
    END TRY
    BEGIN CATCH
        IF @@TRANCOUNT > 0 ROLLBACK TRANSACTION;
        THROW;
    END CATCH
END
GO
