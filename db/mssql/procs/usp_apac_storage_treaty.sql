-- dbo.usp_apac_storage_treaty_upsert: apac storage treaty when the surveyor report arrives
CREATE OR ALTER PROCEDURE dbo.usp_apac_storage_treaty_upsert
    @TreatyNo NVARCHAR(12),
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
          FROM dbo.APAC_STORAGE_TREATY AS t
         WHERE t.[TREATY_NO] = @TreatyNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 2
        UPDATE t
           SET t.[STATUS_CODE] = t.[STATUS_CODE]
          FROM dbo.APAC_STORAGE_TREATY AS t
         WHERE t.[TREATY_NO] = @TreatyNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 3
        UPDATE t
           SET t.[EFFECTIVE_DATE] = CAST(SYSUTCDATETIME() AS DATE)
          FROM dbo.APAC_STORAGE_TREATY AS t
         WHERE t.[TREATY_NO] = @TreatyNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 4
        UPDATE t
           SET t.[CURRENCY_CODE] = t.[CURRENCY_CODE]
          FROM dbo.APAC_STORAGE_TREATY AS t
         WHERE t.[TREATY_NO] = @TreatyNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 5
        UPDATE t
           SET t.[DEDUCTIBLE_AMOUNT] = t.[DEDUCTIBLE_AMOUNT] * 0.95
          FROM dbo.APAC_STORAGE_TREATY AS t
         WHERE t.[TREATY_NO] = @TreatyNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 6
        UPDATE t
           SET t.[CONTACT_EMAIL] = t.[CONTACT_EMAIL]
          FROM dbo.APAC_STORAGE_TREATY AS t
         WHERE t.[TREATY_NO] = @TreatyNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 7
        UPDATE t
           SET t.[RESERVE_AMOUNT] = t.[RESERVE_AMOUNT] * 1.00
          FROM dbo.APAC_STORAGE_TREATY AS t
         WHERE t.[TREATY_NO] = @TreatyNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 8
        UPDATE t
           SET t.[EXPIRY_DATE] = CAST(SYSUTCDATETIME() AS DATE)
          FROM dbo.APAC_STORAGE_TREATY AS t
         WHERE t.[TREATY_NO] = @TreatyNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 9
        UPDATE t
           SET t.[TAX_AMOUNT] = t.[TAX_AMOUNT] * 1.00
          FROM dbo.APAC_STORAGE_TREATY AS t
         WHERE t.[TREATY_NO] = @TreatyNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 10
        UPDATE t
           SET t.[VOYAGE_REF] = t.[VOYAGE_REF]
          FROM dbo.APAC_STORAGE_TREATY AS t
         WHERE t.[TREATY_NO] = @TreatyNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 11
        UPDATE t
           SET t.[UPDATED_TS] = SYSUTCDATETIME()
          FROM dbo.APAC_STORAGE_TREATY AS t
         WHERE t.[TREATY_NO] = @TreatyNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        INSERT INTO dbo.AUDIT_LOG (TABLE_NAME, KEY_VALUE, USER_ID, LOGGED_AT)
        VALUES (N'APAC_STORAGE_TREATY', @TreatyNo, @UserId, SYSUTCDATETIME());
        COMMIT TRANSACTION;
    END TRY
    BEGIN CATCH
        IF @@TRANCOUNT > 0 ROLLBACK TRANSACTION;
        THROW;
    END CATCH
END
GO
