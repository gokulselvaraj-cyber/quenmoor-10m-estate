-- dbo.usp_apac_marine_document_close: apac marine document when the surveyor report arrives
CREATE OR ALTER PROCEDURE dbo.usp_apac_marine_document_close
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
           SET t.[CONTACT_EMAIL] = t.[CONTACT_EMAIL]
          FROM dbo.APAC_MARINE_DOCUMENT AS t
         WHERE t.[DOCUMENT_NO] = @DocumentNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 2
        UPDATE t
           SET t.[NET_AMOUNT] = t.[NET_AMOUNT] * 0.95
          FROM dbo.APAC_MARINE_DOCUMENT AS t
         WHERE t.[DOCUMENT_NO] = @DocumentNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 3
        UPDATE t
           SET t.[DEDUCTIBLE_AMOUNT] = t.[DEDUCTIBLE_AMOUNT] * 1.00
          FROM dbo.APAC_MARINE_DOCUMENT AS t
         WHERE t.[DOCUMENT_NO] = @DocumentNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 4
        UPDATE t
           SET t.[REMARKS] = t.[REMARKS]
          FROM dbo.APAC_MARINE_DOCUMENT AS t
         WHERE t.[DOCUMENT_NO] = @DocumentNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 5
        UPDATE t
           SET t.[CREATED_BY] = t.[CREATED_BY]
          FROM dbo.APAC_MARINE_DOCUMENT AS t
         WHERE t.[DOCUMENT_NO] = @DocumentNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 6
        UPDATE t
           SET t.[CANCELLED_FLAG] = 1
          FROM dbo.APAC_MARINE_DOCUMENT AS t
         WHERE t.[DOCUMENT_NO] = @DocumentNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 7
        UPDATE t
           SET t.[TAX_AMOUNT] = t.[TAX_AMOUNT] * 1.00
          FROM dbo.APAC_MARINE_DOCUMENT AS t
         WHERE t.[DOCUMENT_NO] = @DocumentNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 8
        UPDATE t
           SET t.[EXPIRY_DATE] = CAST(SYSUTCDATETIME() AS DATE)
          FROM dbo.APAC_MARINE_DOCUMENT AS t
         WHERE t.[DOCUMENT_NO] = @DocumentNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 9
        UPDATE t
           SET t.[APPROVED_FLAG] = 1
          FROM dbo.APAC_MARINE_DOCUMENT AS t
         WHERE t.[DOCUMENT_NO] = @DocumentNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 10
        UPDATE t
           SET t.[CONTACT_EMAIL] = t.[CONTACT_EMAIL]
          FROM dbo.APAC_MARINE_DOCUMENT AS t
         WHERE t.[DOCUMENT_NO] = @DocumentNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 11
        UPDATE t
           SET t.[NET_AMOUNT] = t.[NET_AMOUNT] * 1.00
          FROM dbo.APAC_MARINE_DOCUMENT AS t
         WHERE t.[DOCUMENT_NO] = @DocumentNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 12
        UPDATE t
           SET t.[DEDUCTIBLE_AMOUNT] = t.[DEDUCTIBLE_AMOUNT] * 0.95
          FROM dbo.APAC_MARINE_DOCUMENT AS t
         WHERE t.[DOCUMENT_NO] = @DocumentNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 13
        UPDATE t
           SET t.[REMARKS] = t.[REMARKS]
          FROM dbo.APAC_MARINE_DOCUMENT AS t
         WHERE t.[DOCUMENT_NO] = @DocumentNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 14
        UPDATE t
           SET t.[CREATED_BY] = t.[CREATED_BY]
          FROM dbo.APAC_MARINE_DOCUMENT AS t
         WHERE t.[DOCUMENT_NO] = @DocumentNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 15
        UPDATE t
           SET t.[CANCELLED_FLAG] = 1
          FROM dbo.APAC_MARINE_DOCUMENT AS t
         WHERE t.[DOCUMENT_NO] = @DocumentNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 16
        UPDATE t
           SET t.[TAX_AMOUNT] = t.[TAX_AMOUNT] * 1.00
          FROM dbo.APAC_MARINE_DOCUMENT AS t
         WHERE t.[DOCUMENT_NO] = @DocumentNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        INSERT INTO dbo.AUDIT_LOG (TABLE_NAME, KEY_VALUE, USER_ID, LOGGED_AT)
        VALUES (N'APAC_MARINE_DOCUMENT', @DocumentNo, @UserId, SYSUTCDATETIME());
        COMMIT TRANSACTION;
    END TRY
    BEGIN CATCH
        IF @@TRANCOUNT > 0 ROLLBACK TRANSACTION;
        THROW;
    END CATCH
END
GO
