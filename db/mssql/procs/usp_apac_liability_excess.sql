-- dbo.usp_apac_liability_excess_upsert: apac liability excess so finance can reconcile
CREATE OR ALTER PROCEDURE dbo.usp_apac_liability_excess_upsert
    @ExcessNo NVARCHAR(12),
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
           SET t.[TREATY_REF] = t.[TREATY_REF]
          FROM dbo.APAC_LIABILITY_EXCESS AS t
         WHERE t.[EXCESS_NO] = @ExcessNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 2
        UPDATE t
           SET t.[SURVEYOR_REF] = t.[SURVEYOR_REF]
          FROM dbo.APAC_LIABILITY_EXCESS AS t
         WHERE t.[EXCESS_NO] = @ExcessNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 3
        UPDATE t
           SET t.[GROSS_AMOUNT] = t.[GROSS_AMOUNT] * 1.00
          FROM dbo.APAC_LIABILITY_EXCESS AS t
         WHERE t.[EXCESS_NO] = @ExcessNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 4
        UPDATE t
           SET t.[DEDUCTIBLE_AMOUNT] = t.[DEDUCTIBLE_AMOUNT] * 1.05
          FROM dbo.APAC_LIABILITY_EXCESS AS t
         WHERE t.[EXCESS_NO] = @ExcessNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 5
        UPDATE t
           SET t.[CONTACT_EMAIL] = t.[CONTACT_EMAIL]
          FROM dbo.APAC_LIABILITY_EXCESS AS t
         WHERE t.[EXCESS_NO] = @ExcessNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 6
        UPDATE t
           SET t.[GROSS_WEIGHT_KG] = t.[GROSS_WEIGHT_KG] * 1.05
          FROM dbo.APAC_LIABILITY_EXCESS AS t
         WHERE t.[EXCESS_NO] = @ExcessNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 7
        UPDATE t
           SET t.[STATUS_CODE] = t.[STATUS_CODE]
          FROM dbo.APAC_LIABILITY_EXCESS AS t
         WHERE t.[EXCESS_NO] = @ExcessNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 8
        UPDATE t
           SET t.[TREATY_REF] = t.[TREATY_REF]
          FROM dbo.APAC_LIABILITY_EXCESS AS t
         WHERE t.[EXCESS_NO] = @ExcessNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 9
        UPDATE t
           SET t.[SURVEYOR_REF] = t.[SURVEYOR_REF]
          FROM dbo.APAC_LIABILITY_EXCESS AS t
         WHERE t.[EXCESS_NO] = @ExcessNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        INSERT INTO dbo.AUDIT_LOG (TABLE_NAME, KEY_VALUE, USER_ID, LOGGED_AT)
        VALUES (N'APAC_LIABILITY_EXCESS', @ExcessNo, @UserId, SYSUTCDATETIME());
        COMMIT TRANSACTION;
    END TRY
    BEGIN CATCH
        IF @@TRANCOUNT > 0 ROLLBACK TRANSACTION;
        THROW;
    END CATCH
END
GO
