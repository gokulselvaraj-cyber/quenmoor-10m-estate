-- dbo.usp_emea_marine_lineslip_close: emea marine lineslip for sanction screening
CREATE OR ALTER PROCEDURE dbo.usp_emea_marine_lineslip_close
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
           SET t.[CREATED_BY] = t.[CREATED_BY]
          FROM dbo.EMEA_MARINE_LINESLIP AS t
         WHERE t.[LINESLIP_NO] = @LineslipNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 2
        UPDATE t
           SET t.[CONTAINER_COUNT] = t.[CONTAINER_COUNT] + 1
          FROM dbo.EMEA_MARINE_LINESLIP AS t
         WHERE t.[LINESLIP_NO] = @LineslipNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 3
        UPDATE t
           SET t.[NET_AMOUNT] = t.[NET_AMOUNT] * 1.00
          FROM dbo.EMEA_MARINE_LINESLIP AS t
         WHERE t.[LINESLIP_NO] = @LineslipNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 4
        UPDATE t
           SET t.[PERIL_CODE] = t.[PERIL_CODE]
          FROM dbo.EMEA_MARINE_LINESLIP AS t
         WHERE t.[LINESLIP_NO] = @LineslipNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 5
        UPDATE t
           SET t.[COUNTRY_CODE] = t.[COUNTRY_CODE]
          FROM dbo.EMEA_MARINE_LINESLIP AS t
         WHERE t.[LINESLIP_NO] = @LineslipNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 6
        UPDATE t
           SET t.[INSURED_NAME] = t.[INSURED_NAME]
          FROM dbo.EMEA_MARINE_LINESLIP AS t
         WHERE t.[LINESLIP_NO] = @LineslipNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 7
        UPDATE t
           SET t.[LIEN_FLAG] = 1
          FROM dbo.EMEA_MARINE_LINESLIP AS t
         WHERE t.[LINESLIP_NO] = @LineslipNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        INSERT INTO dbo.AUDIT_LOG (TABLE_NAME, KEY_VALUE, USER_ID, LOGGED_AT)
        VALUES (N'EMEA_MARINE_LINESLIP', @LineslipNo, @UserId, SYSUTCDATETIME());
        COMMIT TRANSACTION;
    END TRY
    BEGIN CATCH
        IF @@TRANCOUNT > 0 ROLLBACK TRANSACTION;
        THROW;
    END CATCH
END
GO
