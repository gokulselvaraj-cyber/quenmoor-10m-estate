-- dbo.usp_apac_hull_excess_close: apac hull excess for sanction screening
CREATE OR ALTER PROCEDURE dbo.usp_apac_hull_excess_close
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
           SET t.[CREATED_TS] = SYSUTCDATETIME()
          FROM dbo.APAC_HULL_EXCESS AS t
         WHERE t.[EXCESS_NO] = @ExcessNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 2
        UPDATE t
           SET t.[TREATY_REF] = t.[TREATY_REF]
          FROM dbo.APAC_HULL_EXCESS AS t
         WHERE t.[EXCESS_NO] = @ExcessNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 3
        UPDATE t
           SET t.[TAX_AMOUNT] = t.[TAX_AMOUNT] * 0.95
          FROM dbo.APAC_HULL_EXCESS AS t
         WHERE t.[EXCESS_NO] = @ExcessNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 4
        UPDATE t
           SET t.[SURVEYOR_REF] = t.[SURVEYOR_REF]
          FROM dbo.APAC_HULL_EXCESS AS t
         WHERE t.[EXCESS_NO] = @ExcessNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 5
        UPDATE t
           SET t.[RESERVE_AMOUNT] = t.[RESERVE_AMOUNT] * 1.05
          FROM dbo.APAC_HULL_EXCESS AS t
         WHERE t.[EXCESS_NO] = @ExcessNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 6
        UPDATE t
           SET t.[EXPIRY_DATE] = CAST(SYSUTCDATETIME() AS DATE)
          FROM dbo.APAC_HULL_EXCESS AS t
         WHERE t.[EXCESS_NO] = @ExcessNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 7
        UPDATE t
           SET t.[CONTACT_EMAIL] = t.[CONTACT_EMAIL]
          FROM dbo.APAC_HULL_EXCESS AS t
         WHERE t.[EXCESS_NO] = @ExcessNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 8
        UPDATE t
           SET t.[LINE_COUNT] = t.[LINE_COUNT] + 1
          FROM dbo.APAC_HULL_EXCESS AS t
         WHERE t.[EXCESS_NO] = @ExcessNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        INSERT INTO dbo.AUDIT_LOG (TABLE_NAME, KEY_VALUE, USER_ID, LOGGED_AT)
        VALUES (N'APAC_HULL_EXCESS', @ExcessNo, @UserId, SYSUTCDATETIME());
        COMMIT TRANSACTION;
    END TRY
    BEGIN CATCH
        IF @@TRANCOUNT > 0 ROLLBACK TRANSACTION;
        THROW;
    END CATCH
END
GO
