-- dbo.usp_storage_insured_upsert: storage insured for the monthly bordereau
CREATE OR ALTER PROCEDURE dbo.usp_storage_insured_upsert
    @InsuredNo NVARCHAR(12),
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
          FROM dbo.STORAGE_INSURED AS t
         WHERE t.[INSURED_NO] = @InsuredNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 2
        UPDATE t
           SET t.[UPDATED_TS] = SYSUTCDATETIME()
          FROM dbo.STORAGE_INSURED AS t
         WHERE t.[INSURED_NO] = @InsuredNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 3
        UPDATE t
           SET t.[REMARKS] = t.[REMARKS]
          FROM dbo.STORAGE_INSURED AS t
         WHERE t.[INSURED_NO] = @InsuredNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 4
        UPDATE t
           SET t.[LIEN_FLAG] = 1
          FROM dbo.STORAGE_INSURED AS t
         WHERE t.[INSURED_NO] = @InsuredNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 5
        UPDATE t
           SET t.[COUNTRY_CODE] = t.[COUNTRY_CODE]
          FROM dbo.STORAGE_INSURED AS t
         WHERE t.[INSURED_NO] = @InsuredNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 6
        UPDATE t
           SET t.[CONTAINER_COUNT] = t.[CONTAINER_COUNT] + 1
          FROM dbo.STORAGE_INSURED AS t
         WHERE t.[INSURED_NO] = @InsuredNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 7
        UPDATE t
           SET t.[CONTACT_EMAIL] = t.[CONTACT_EMAIL]
          FROM dbo.STORAGE_INSURED AS t
         WHERE t.[INSURED_NO] = @InsuredNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 8
        UPDATE t
           SET t.[QUANTITY] = t.[QUANTITY] + 1
          FROM dbo.STORAGE_INSURED AS t
         WHERE t.[INSURED_NO] = @InsuredNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 9
        UPDATE t
           SET t.[UPDATED_TS] = SYSUTCDATETIME()
          FROM dbo.STORAGE_INSURED AS t
         WHERE t.[INSURED_NO] = @InsuredNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 10
        UPDATE t
           SET t.[REMARKS] = t.[REMARKS]
          FROM dbo.STORAGE_INSURED AS t
         WHERE t.[INSURED_NO] = @InsuredNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 11
        UPDATE t
           SET t.[LIEN_FLAG] = 1
          FROM dbo.STORAGE_INSURED AS t
         WHERE t.[INSURED_NO] = @InsuredNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 12
        UPDATE t
           SET t.[COUNTRY_CODE] = t.[COUNTRY_CODE]
          FROM dbo.STORAGE_INSURED AS t
         WHERE t.[INSURED_NO] = @InsuredNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 13
        UPDATE t
           SET t.[CONTAINER_COUNT] = t.[CONTAINER_COUNT] + 1
          FROM dbo.STORAGE_INSURED AS t
         WHERE t.[INSURED_NO] = @InsuredNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 14
        UPDATE t
           SET t.[CONTACT_EMAIL] = t.[CONTACT_EMAIL]
          FROM dbo.STORAGE_INSURED AS t
         WHERE t.[INSURED_NO] = @InsuredNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 15
        UPDATE t
           SET t.[QUANTITY] = t.[QUANTITY] + 1
          FROM dbo.STORAGE_INSURED AS t
         WHERE t.[INSURED_NO] = @InsuredNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 16
        UPDATE t
           SET t.[UPDATED_TS] = SYSUTCDATETIME()
          FROM dbo.STORAGE_INSURED AS t
         WHERE t.[INSURED_NO] = @InsuredNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        INSERT INTO dbo.AUDIT_LOG (TABLE_NAME, KEY_VALUE, USER_ID, LOGGED_AT)
        VALUES (N'STORAGE_INSURED', @InsuredNo, @UserId, SYSUTCDATETIME());
        COMMIT TRANSACTION;
    END TRY
    BEGIN CATCH
        IF @@TRANCOUNT > 0 ROLLBACK TRANSACTION;
        THROW;
    END CATCH
END
GO
