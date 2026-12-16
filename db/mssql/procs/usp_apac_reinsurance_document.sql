-- dbo.usp_apac_reinsurance_document_archive: apac reinsurance document ahead of the audit cut-off
CREATE OR ALTER PROCEDURE dbo.usp_apac_reinsurance_document_archive
    @DocumentNo NVARCHAR(12),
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
           SET t.[VESSEL_NAME] = t.[VESSEL_NAME]
          FROM dbo.APAC_REINSURANCE_DOCUMENT AS t
         WHERE t.[DOCUMENT_NO] = @DocumentNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 2
        UPDATE t
           SET t.[EXPIRY_DATE] = CAST(SYSUTCDATETIME() AS DATE)
          FROM dbo.APAC_REINSURANCE_DOCUMENT AS t
         WHERE t.[DOCUMENT_NO] = @DocumentNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 3
        UPDATE t
           SET t.[CREATED_BY] = t.[CREATED_BY]
          FROM dbo.APAC_REINSURANCE_DOCUMENT AS t
         WHERE t.[DOCUMENT_NO] = @DocumentNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 4
        UPDATE t
           SET t.[LIEN_FLAG] = 1
          FROM dbo.APAC_REINSURANCE_DOCUMENT AS t
         WHERE t.[DOCUMENT_NO] = @DocumentNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 5
        UPDATE t
           SET t.[GROSS_AMOUNT] = t.[GROSS_AMOUNT] * 1.05
          FROM dbo.APAC_REINSURANCE_DOCUMENT AS t
         WHERE t.[DOCUMENT_NO] = @DocumentNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 6
        UPDATE t
           SET t.[RESERVE_AMOUNT] = t.[RESERVE_AMOUNT] * 1.00
          FROM dbo.APAC_REINSURANCE_DOCUMENT AS t
         WHERE t.[DOCUMENT_NO] = @DocumentNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 7
        UPDATE t
           SET t.[TREATY_REF] = t.[TREATY_REF]
          FROM dbo.APAC_REINSURANCE_DOCUMENT AS t
         WHERE t.[DOCUMENT_NO] = @DocumentNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 8
        UPDATE t
           SET t.[VESSEL_NAME] = t.[VESSEL_NAME]
          FROM dbo.APAC_REINSURANCE_DOCUMENT AS t
         WHERE t.[DOCUMENT_NO] = @DocumentNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 9
        UPDATE t
           SET t.[EXPIRY_DATE] = CAST(SYSUTCDATETIME() AS DATE)
          FROM dbo.APAC_REINSURANCE_DOCUMENT AS t
         WHERE t.[DOCUMENT_NO] = @DocumentNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 10
        UPDATE t
           SET t.[CREATED_BY] = t.[CREATED_BY]
          FROM dbo.APAC_REINSURANCE_DOCUMENT AS t
         WHERE t.[DOCUMENT_NO] = @DocumentNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 11
        UPDATE t
           SET t.[LIEN_FLAG] = 1
          FROM dbo.APAC_REINSURANCE_DOCUMENT AS t
         WHERE t.[DOCUMENT_NO] = @DocumentNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 12
        UPDATE t
           SET t.[GROSS_AMOUNT] = t.[GROSS_AMOUNT] * 1.00
          FROM dbo.APAC_REINSURANCE_DOCUMENT AS t
         WHERE t.[DOCUMENT_NO] = @DocumentNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        INSERT INTO dbo.AUDIT_LOG (TABLE_NAME, KEY_VALUE, USER_ID, LOGGED_AT)
        VALUES (N'APAC_REINSURANCE_DOCUMENT', @DocumentNo, @UserId, SYSUTCDATETIME());
        COMMIT TRANSACTION;
    END TRY
    BEGIN CATCH
        IF @@TRANCOUNT > 0 ROLLBACK TRANSACTION;
        THROW;
    END CATCH
END
GO
