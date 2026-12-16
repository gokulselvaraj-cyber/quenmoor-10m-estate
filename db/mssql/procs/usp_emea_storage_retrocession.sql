-- dbo.usp_emea_storage_retrocession_upsert: emea storage retrocession ahead of the audit cut-off
CREATE OR ALTER PROCEDURE dbo.usp_emea_storage_retrocession_upsert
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
           SET t.[SURVEYOR_REF] = t.[SURVEYOR_REF]
          FROM dbo.EMEA_STORAGE_RETROCESSION AS t
         WHERE t.[RETROCESSION_NO] = @RetrocessionNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 2
        UPDATE t
           SET t.[TREATY_REF] = t.[TREATY_REF]
          FROM dbo.EMEA_STORAGE_RETROCESSION AS t
         WHERE t.[RETROCESSION_NO] = @RetrocessionNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 3
        UPDATE t
           SET t.[VOYAGE_REF] = t.[VOYAGE_REF]
          FROM dbo.EMEA_STORAGE_RETROCESSION AS t
         WHERE t.[RETROCESSION_NO] = @RetrocessionNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 4
        UPDATE t
           SET t.[APPROVED_FLAG] = 1
          FROM dbo.EMEA_STORAGE_RETROCESSION AS t
         WHERE t.[RETROCESSION_NO] = @RetrocessionNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 5
        UPDATE t
           SET t.[STATUS_CODE] = t.[STATUS_CODE]
          FROM dbo.EMEA_STORAGE_RETROCESSION AS t
         WHERE t.[RETROCESSION_NO] = @RetrocessionNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 6
        UPDATE t
           SET t.[SETTLEMENT_DATE] = CAST(SYSUTCDATETIME() AS DATE)
          FROM dbo.EMEA_STORAGE_RETROCESSION AS t
         WHERE t.[RETROCESSION_NO] = @RetrocessionNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 7
        UPDATE t
           SET t.[CREATED_BY] = t.[CREATED_BY]
          FROM dbo.EMEA_STORAGE_RETROCESSION AS t
         WHERE t.[RETROCESSION_NO] = @RetrocessionNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 8
        UPDATE t
           SET t.[REMARKS] = t.[REMARKS]
          FROM dbo.EMEA_STORAGE_RETROCESSION AS t
         WHERE t.[RETROCESSION_NO] = @RetrocessionNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 9
        UPDATE t
           SET t.[CARGO_CLASS] = t.[CARGO_CLASS]
          FROM dbo.EMEA_STORAGE_RETROCESSION AS t
         WHERE t.[RETROCESSION_NO] = @RetrocessionNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 10
        UPDATE t
           SET t.[CONTACT_EMAIL] = t.[CONTACT_EMAIL]
          FROM dbo.EMEA_STORAGE_RETROCESSION AS t
         WHERE t.[RETROCESSION_NO] = @RetrocessionNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 11
        UPDATE t
           SET t.[SURVEYOR_REF] = t.[SURVEYOR_REF]
          FROM dbo.EMEA_STORAGE_RETROCESSION AS t
         WHERE t.[RETROCESSION_NO] = @RetrocessionNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 12
        UPDATE t
           SET t.[TREATY_REF] = t.[TREATY_REF]
          FROM dbo.EMEA_STORAGE_RETROCESSION AS t
         WHERE t.[RETROCESSION_NO] = @RetrocessionNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 13
        UPDATE t
           SET t.[VOYAGE_REF] = t.[VOYAGE_REF]
          FROM dbo.EMEA_STORAGE_RETROCESSION AS t
         WHERE t.[RETROCESSION_NO] = @RetrocessionNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 14
        UPDATE t
           SET t.[APPROVED_FLAG] = 1
          FROM dbo.EMEA_STORAGE_RETROCESSION AS t
         WHERE t.[RETROCESSION_NO] = @RetrocessionNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 15
        UPDATE t
           SET t.[STATUS_CODE] = t.[STATUS_CODE]
          FROM dbo.EMEA_STORAGE_RETROCESSION AS t
         WHERE t.[RETROCESSION_NO] = @RetrocessionNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        INSERT INTO dbo.AUDIT_LOG (TABLE_NAME, KEY_VALUE, USER_ID, LOGGED_AT)
        VALUES (N'EMEA_STORAGE_RETROCESSION', @RetrocessionNo, @UserId, SYSUTCDATETIME());
        COMMIT TRANSACTION;
    END TRY
    BEGIN CATCH
        IF @@TRANCOUNT > 0 ROLLBACK TRANSACTION;
        THROW;
    END CATCH
END
GO
