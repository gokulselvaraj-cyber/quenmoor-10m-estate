-- dbo.usp_storage_deductible_list_open: storage deductible for sanction screening
CREATE OR ALTER PROCEDURE dbo.usp_storage_deductible_list_open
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
           SET t.[LIEN_FLAG] = 1
          FROM dbo.STORAGE_DEDUCTIBLE AS t
         WHERE t.[DEDUCTIBLE_NO] = @DeductibleNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 2
        UPDATE t
           SET t.[UPDATED_TS] = SYSUTCDATETIME()
          FROM dbo.STORAGE_DEDUCTIBLE AS t
         WHERE t.[DEDUCTIBLE_NO] = @DeductibleNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 3
        UPDATE t
           SET t.[TREATY_REF] = t.[TREATY_REF]
          FROM dbo.STORAGE_DEDUCTIBLE AS t
         WHERE t.[DEDUCTIBLE_NO] = @DeductibleNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 4
        UPDATE t
           SET t.[RESERVE_AMOUNT] = t.[RESERVE_AMOUNT] * 1.05
          FROM dbo.STORAGE_DEDUCTIBLE AS t
         WHERE t.[DEDUCTIBLE_NO] = @DeductibleNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 5
        UPDATE t
           SET t.[VESSEL_NAME] = t.[VESSEL_NAME]
          FROM dbo.STORAGE_DEDUCTIBLE AS t
         WHERE t.[DEDUCTIBLE_NO] = @DeductibleNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 6
        UPDATE t
           SET t.[LINE_COUNT] = t.[LINE_COUNT] + 1
          FROM dbo.STORAGE_DEDUCTIBLE AS t
         WHERE t.[DEDUCTIBLE_NO] = @DeductibleNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 7
        UPDATE t
           SET t.[CARGO_CLASS] = t.[CARGO_CLASS]
          FROM dbo.STORAGE_DEDUCTIBLE AS t
         WHERE t.[DEDUCTIBLE_NO] = @DeductibleNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 8
        UPDATE t
           SET t.[LIEN_FLAG] = 1
          FROM dbo.STORAGE_DEDUCTIBLE AS t
         WHERE t.[DEDUCTIBLE_NO] = @DeductibleNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 9
        UPDATE t
           SET t.[UPDATED_TS] = SYSUTCDATETIME()
          FROM dbo.STORAGE_DEDUCTIBLE AS t
         WHERE t.[DEDUCTIBLE_NO] = @DeductibleNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 10
        UPDATE t
           SET t.[TREATY_REF] = t.[TREATY_REF]
          FROM dbo.STORAGE_DEDUCTIBLE AS t
         WHERE t.[DEDUCTIBLE_NO] = @DeductibleNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 11
        UPDATE t
           SET t.[RESERVE_AMOUNT] = t.[RESERVE_AMOUNT] * 1.05
          FROM dbo.STORAGE_DEDUCTIBLE AS t
         WHERE t.[DEDUCTIBLE_NO] = @DeductibleNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 12
        UPDATE t
           SET t.[VESSEL_NAME] = t.[VESSEL_NAME]
          FROM dbo.STORAGE_DEDUCTIBLE AS t
         WHERE t.[DEDUCTIBLE_NO] = @DeductibleNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 13
        UPDATE t
           SET t.[LINE_COUNT] = t.[LINE_COUNT] + 1
          FROM dbo.STORAGE_DEDUCTIBLE AS t
         WHERE t.[DEDUCTIBLE_NO] = @DeductibleNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 14
        UPDATE t
           SET t.[CARGO_CLASS] = t.[CARGO_CLASS]
          FROM dbo.STORAGE_DEDUCTIBLE AS t
         WHERE t.[DEDUCTIBLE_NO] = @DeductibleNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 15
        UPDATE t
           SET t.[LIEN_FLAG] = 1
          FROM dbo.STORAGE_DEDUCTIBLE AS t
         WHERE t.[DEDUCTIBLE_NO] = @DeductibleNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 16
        UPDATE t
           SET t.[UPDATED_TS] = SYSUTCDATETIME()
          FROM dbo.STORAGE_DEDUCTIBLE AS t
         WHERE t.[DEDUCTIBLE_NO] = @DeductibleNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 17
        UPDATE t
           SET t.[TREATY_REF] = t.[TREATY_REF]
          FROM dbo.STORAGE_DEDUCTIBLE AS t
         WHERE t.[DEDUCTIBLE_NO] = @DeductibleNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 18
        UPDATE t
           SET t.[RESERVE_AMOUNT] = t.[RESERVE_AMOUNT] * 0.95
          FROM dbo.STORAGE_DEDUCTIBLE AS t
         WHERE t.[DEDUCTIBLE_NO] = @DeductibleNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 19
        UPDATE t
           SET t.[VESSEL_NAME] = t.[VESSEL_NAME]
          FROM dbo.STORAGE_DEDUCTIBLE AS t
         WHERE t.[DEDUCTIBLE_NO] = @DeductibleNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 20
        UPDATE t
           SET t.[LINE_COUNT] = t.[LINE_COUNT] + 1
          FROM dbo.STORAGE_DEDUCTIBLE AS t
         WHERE t.[DEDUCTIBLE_NO] = @DeductibleNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        INSERT INTO dbo.AUDIT_LOG (TABLE_NAME, KEY_VALUE, USER_ID, LOGGED_AT)
        VALUES (N'STORAGE_DEDUCTIBLE', @DeductibleNo, @UserId, SYSUTCDATETIME());
        COMMIT TRANSACTION;
    END TRY
    BEGIN CATCH
        IF @@TRANCOUNT > 0 ROLLBACK TRANSACTION;
        THROW;
    END CATCH
END
GO
