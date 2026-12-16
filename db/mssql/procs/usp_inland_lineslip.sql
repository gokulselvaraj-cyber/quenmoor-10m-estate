-- dbo.usp_inland_lineslip_upsert: inland lineslip for sanction screening
CREATE OR ALTER PROCEDURE dbo.usp_inland_lineslip_upsert
    @LineslipNo NVARCHAR(12),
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
           SET t.[LINE_COUNT] = t.[LINE_COUNT] + 1
          FROM dbo.INLAND_LINESLIP AS t
         WHERE t.[LINESLIP_NO] = @LineslipNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 2
        UPDATE t
           SET t.[CANCELLED_FLAG] = 1
          FROM dbo.INLAND_LINESLIP AS t
         WHERE t.[LINESLIP_NO] = @LineslipNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 3
        UPDATE t
           SET t.[STATUS_CODE] = t.[STATUS_CODE]
          FROM dbo.INLAND_LINESLIP AS t
         WHERE t.[LINESLIP_NO] = @LineslipNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 4
        UPDATE t
           SET t.[APPROVED_FLAG] = 1
          FROM dbo.INLAND_LINESLIP AS t
         WHERE t.[LINESLIP_NO] = @LineslipNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 5
        UPDATE t
           SET t.[PRIORITY] = t.[PRIORITY] + 1
          FROM dbo.INLAND_LINESLIP AS t
         WHERE t.[LINESLIP_NO] = @LineslipNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 6
        UPDATE t
           SET t.[BROKER_REF] = t.[BROKER_REF]
          FROM dbo.INLAND_LINESLIP AS t
         WHERE t.[LINESLIP_NO] = @LineslipNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 7
        UPDATE t
           SET t.[NET_AMOUNT] = t.[NET_AMOUNT] * 0.95
          FROM dbo.INLAND_LINESLIP AS t
         WHERE t.[LINESLIP_NO] = @LineslipNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 8
        UPDATE t
           SET t.[LINE_COUNT] = t.[LINE_COUNT] + 1
          FROM dbo.INLAND_LINESLIP AS t
         WHERE t.[LINESLIP_NO] = @LineslipNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 9
        UPDATE t
           SET t.[CANCELLED_FLAG] = 1
          FROM dbo.INLAND_LINESLIP AS t
         WHERE t.[LINESLIP_NO] = @LineslipNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 10
        UPDATE t
           SET t.[STATUS_CODE] = t.[STATUS_CODE]
          FROM dbo.INLAND_LINESLIP AS t
         WHERE t.[LINESLIP_NO] = @LineslipNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 11
        UPDATE t
           SET t.[APPROVED_FLAG] = 1
          FROM dbo.INLAND_LINESLIP AS t
         WHERE t.[LINESLIP_NO] = @LineslipNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 12
        UPDATE t
           SET t.[PRIORITY] = t.[PRIORITY] + 1
          FROM dbo.INLAND_LINESLIP AS t
         WHERE t.[LINESLIP_NO] = @LineslipNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        INSERT INTO dbo.AUDIT_LOG (TABLE_NAME, KEY_VALUE, USER_ID, LOGGED_AT)
        VALUES (N'INLAND_LINESLIP', @LineslipNo, @UserId, SYSUTCDATETIME());
        COMMIT TRANSACTION;
    END TRY
    BEGIN CATCH
        IF @@TRANCOUNT > 0 ROLLBACK TRANSACTION;
        THROW;
    END CATCH
END
GO
