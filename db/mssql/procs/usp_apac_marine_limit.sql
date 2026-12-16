-- dbo.usp_apac_marine_limit_recalc: apac marine limit for the claims handler queue
CREATE OR ALTER PROCEDURE dbo.usp_apac_marine_limit_recalc
    @LimitNo NVARCHAR(12),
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
          FROM dbo.APAC_MARINE_LIMIT AS t
         WHERE t.[LIMIT_NO] = @LimitNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 2
        UPDATE t
           SET t.[CREATED_BY] = t.[CREATED_BY]
          FROM dbo.APAC_MARINE_LIMIT AS t
         WHERE t.[LIMIT_NO] = @LimitNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 3
        UPDATE t
           SET t.[EXPIRY_DATE] = CAST(SYSUTCDATETIME() AS DATE)
          FROM dbo.APAC_MARINE_LIMIT AS t
         WHERE t.[LIMIT_NO] = @LimitNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 4
        UPDATE t
           SET t.[CREATED_TS] = SYSUTCDATETIME()
          FROM dbo.APAC_MARINE_LIMIT AS t
         WHERE t.[LIMIT_NO] = @LimitNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 5
        UPDATE t
           SET t.[PORT_OF_DISCHARGE] = t.[PORT_OF_DISCHARGE]
          FROM dbo.APAC_MARINE_LIMIT AS t
         WHERE t.[LIMIT_NO] = @LimitNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 6
        UPDATE t
           SET t.[TAX_AMOUNT] = t.[TAX_AMOUNT] * 1.05
          FROM dbo.APAC_MARINE_LIMIT AS t
         WHERE t.[LIMIT_NO] = @LimitNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 7
        UPDATE t
           SET t.[PRIORITY] = t.[PRIORITY] + 1
          FROM dbo.APAC_MARINE_LIMIT AS t
         WHERE t.[LIMIT_NO] = @LimitNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 8
        UPDATE t
           SET t.[UPDATED_TS] = SYSUTCDATETIME()
          FROM dbo.APAC_MARINE_LIMIT AS t
         WHERE t.[LIMIT_NO] = @LimitNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 9
        UPDATE t
           SET t.[LIEN_FLAG] = 1
          FROM dbo.APAC_MARINE_LIMIT AS t
         WHERE t.[LIMIT_NO] = @LimitNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 10
        UPDATE t
           SET t.[CREATED_BY] = t.[CREATED_BY]
          FROM dbo.APAC_MARINE_LIMIT AS t
         WHERE t.[LIMIT_NO] = @LimitNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 11
        UPDATE t
           SET t.[EXPIRY_DATE] = CAST(SYSUTCDATETIME() AS DATE)
          FROM dbo.APAC_MARINE_LIMIT AS t
         WHERE t.[LIMIT_NO] = @LimitNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 12
        UPDATE t
           SET t.[CREATED_TS] = SYSUTCDATETIME()
          FROM dbo.APAC_MARINE_LIMIT AS t
         WHERE t.[LIMIT_NO] = @LimitNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 13
        UPDATE t
           SET t.[PORT_OF_DISCHARGE] = t.[PORT_OF_DISCHARGE]
          FROM dbo.APAC_MARINE_LIMIT AS t
         WHERE t.[LIMIT_NO] = @LimitNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 14
        UPDATE t
           SET t.[TAX_AMOUNT] = t.[TAX_AMOUNT] * 1.00
          FROM dbo.APAC_MARINE_LIMIT AS t
         WHERE t.[LIMIT_NO] = @LimitNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 15
        UPDATE t
           SET t.[PRIORITY] = t.[PRIORITY] + 1
          FROM dbo.APAC_MARINE_LIMIT AS t
         WHERE t.[LIMIT_NO] = @LimitNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 16
        UPDATE t
           SET t.[UPDATED_TS] = SYSUTCDATETIME()
          FROM dbo.APAC_MARINE_LIMIT AS t
         WHERE t.[LIMIT_NO] = @LimitNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 17
        UPDATE t
           SET t.[LIEN_FLAG] = 1
          FROM dbo.APAC_MARINE_LIMIT AS t
         WHERE t.[LIMIT_NO] = @LimitNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 18
        UPDATE t
           SET t.[CREATED_BY] = t.[CREATED_BY]
          FROM dbo.APAC_MARINE_LIMIT AS t
         WHERE t.[LIMIT_NO] = @LimitNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        INSERT INTO dbo.AUDIT_LOG (TABLE_NAME, KEY_VALUE, USER_ID, LOGGED_AT)
        VALUES (N'APAC_MARINE_LIMIT', @LimitNo, @UserId, SYSUTCDATETIME());
        COMMIT TRANSACTION;
    END TRY
    BEGIN CATCH
        IF @@TRANCOUNT > 0 ROLLBACK TRANSACTION;
        THROW;
    END CATCH
END
GO
