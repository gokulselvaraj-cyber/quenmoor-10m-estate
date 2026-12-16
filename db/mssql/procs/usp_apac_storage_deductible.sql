-- dbo.usp_apac_storage_deductible_upsert: apac storage deductible for sanction screening
CREATE OR ALTER PROCEDURE dbo.usp_apac_storage_deductible_upsert
    @DeductibleNo NVARCHAR(12),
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
          FROM dbo.APAC_STORAGE_DEDUCTIBLE AS t
         WHERE t.[DEDUCTIBLE_NO] = @DeductibleNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 2
        UPDATE t
           SET t.[UPDATED_TS] = SYSUTCDATETIME()
          FROM dbo.APAC_STORAGE_DEDUCTIBLE AS t
         WHERE t.[DEDUCTIBLE_NO] = @DeductibleNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 3
        UPDATE t
           SET t.[CONTACT_EMAIL] = t.[CONTACT_EMAIL]
          FROM dbo.APAC_STORAGE_DEDUCTIBLE AS t
         WHERE t.[DEDUCTIBLE_NO] = @DeductibleNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 4
        UPDATE t
           SET t.[SURVEYOR_REF] = t.[SURVEYOR_REF]
          FROM dbo.APAC_STORAGE_DEDUCTIBLE AS t
         WHERE t.[DEDUCTIBLE_NO] = @DeductibleNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 5
        UPDATE t
           SET t.[STATUS_CODE] = t.[STATUS_CODE]
          FROM dbo.APAC_STORAGE_DEDUCTIBLE AS t
         WHERE t.[DEDUCTIBLE_NO] = @DeductibleNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 6
        UPDATE t
           SET t.[CREATED_TS] = SYSUTCDATETIME()
          FROM dbo.APAC_STORAGE_DEDUCTIBLE AS t
         WHERE t.[DEDUCTIBLE_NO] = @DeductibleNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 7
        UPDATE t
           SET t.[REMARKS] = t.[REMARKS]
          FROM dbo.APAC_STORAGE_DEDUCTIBLE AS t
         WHERE t.[DEDUCTIBLE_NO] = @DeductibleNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 8
        UPDATE t
           SET t.[EFFECTIVE_DATE] = CAST(SYSUTCDATETIME() AS DATE)
          FROM dbo.APAC_STORAGE_DEDUCTIBLE AS t
         WHERE t.[DEDUCTIBLE_NO] = @DeductibleNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 9
        UPDATE t
           SET t.[PRIORITY] = t.[PRIORITY] + 1
          FROM dbo.APAC_STORAGE_DEDUCTIBLE AS t
         WHERE t.[DEDUCTIBLE_NO] = @DeductibleNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 10
        UPDATE t
           SET t.[RATE_PCT] = t.[RATE_PCT] * 1.05
          FROM dbo.APAC_STORAGE_DEDUCTIBLE AS t
         WHERE t.[DEDUCTIBLE_NO] = @DeductibleNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        INSERT INTO dbo.AUDIT_LOG (TABLE_NAME, KEY_VALUE, USER_ID, LOGGED_AT)
        VALUES (N'APAC_STORAGE_DEDUCTIBLE', @DeductibleNo, @UserId, SYSUTCDATETIME());
        COMMIT TRANSACTION;
    END TRY
    BEGIN CATCH
        IF @@TRANCOUNT > 0 ROLLBACK TRANSACTION;
        THROW;
    END CATCH
END
GO
