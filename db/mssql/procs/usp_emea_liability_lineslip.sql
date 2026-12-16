-- dbo.usp_emea_liability_lineslip_close: emea liability lineslip when the vessel changes flag
CREATE OR ALTER PROCEDURE dbo.usp_emea_liability_lineslip_close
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
           SET t.[VOYAGE_REF] = t.[VOYAGE_REF]
          FROM dbo.EMEA_LIABILITY_LINESLIP AS t
         WHERE t.[LINESLIP_NO] = @LineslipNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 2
        UPDATE t
           SET t.[UPDATED_TS] = SYSUTCDATETIME()
          FROM dbo.EMEA_LIABILITY_LINESLIP AS t
         WHERE t.[LINESLIP_NO] = @LineslipNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 3
        UPDATE t
           SET t.[RATE_PCT] = t.[RATE_PCT] * 1.05
          FROM dbo.EMEA_LIABILITY_LINESLIP AS t
         WHERE t.[LINESLIP_NO] = @LineslipNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 4
        UPDATE t
           SET t.[SURVEYOR_REF] = t.[SURVEYOR_REF]
          FROM dbo.EMEA_LIABILITY_LINESLIP AS t
         WHERE t.[LINESLIP_NO] = @LineslipNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 5
        UPDATE t
           SET t.[NET_AMOUNT] = t.[NET_AMOUNT] * 1.05
          FROM dbo.EMEA_LIABILITY_LINESLIP AS t
         WHERE t.[LINESLIP_NO] = @LineslipNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 6
        UPDATE t
           SET t.[LIEN_FLAG] = 1
          FROM dbo.EMEA_LIABILITY_LINESLIP AS t
         WHERE t.[LINESLIP_NO] = @LineslipNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 7
        UPDATE t
           SET t.[CANCELLED_FLAG] = 1
          FROM dbo.EMEA_LIABILITY_LINESLIP AS t
         WHERE t.[LINESLIP_NO] = @LineslipNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 8
        UPDATE t
           SET t.[STATUS_CODE] = t.[STATUS_CODE]
          FROM dbo.EMEA_LIABILITY_LINESLIP AS t
         WHERE t.[LINESLIP_NO] = @LineslipNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 9
        UPDATE t
           SET t.[BROKER_REF] = t.[BROKER_REF]
          FROM dbo.EMEA_LIABILITY_LINESLIP AS t
         WHERE t.[LINESLIP_NO] = @LineslipNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 10
        UPDATE t
           SET t.[TAX_AMOUNT] = t.[TAX_AMOUNT] * 0.95
          FROM dbo.EMEA_LIABILITY_LINESLIP AS t
         WHERE t.[LINESLIP_NO] = @LineslipNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 11
        UPDATE t
           SET t.[VOYAGE_REF] = t.[VOYAGE_REF]
          FROM dbo.EMEA_LIABILITY_LINESLIP AS t
         WHERE t.[LINESLIP_NO] = @LineslipNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 12
        UPDATE t
           SET t.[UPDATED_TS] = SYSUTCDATETIME()
          FROM dbo.EMEA_LIABILITY_LINESLIP AS t
         WHERE t.[LINESLIP_NO] = @LineslipNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 13
        UPDATE t
           SET t.[RATE_PCT] = t.[RATE_PCT] * 1.00
          FROM dbo.EMEA_LIABILITY_LINESLIP AS t
         WHERE t.[LINESLIP_NO] = @LineslipNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 14
        UPDATE t
           SET t.[SURVEYOR_REF] = t.[SURVEYOR_REF]
          FROM dbo.EMEA_LIABILITY_LINESLIP AS t
         WHERE t.[LINESLIP_NO] = @LineslipNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 15
        UPDATE t
           SET t.[NET_AMOUNT] = t.[NET_AMOUNT] * 1.00
          FROM dbo.EMEA_LIABILITY_LINESLIP AS t
         WHERE t.[LINESLIP_NO] = @LineslipNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 16
        UPDATE t
           SET t.[LIEN_FLAG] = 1
          FROM dbo.EMEA_LIABILITY_LINESLIP AS t
         WHERE t.[LINESLIP_NO] = @LineslipNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 17
        UPDATE t
           SET t.[CANCELLED_FLAG] = 1
          FROM dbo.EMEA_LIABILITY_LINESLIP AS t
         WHERE t.[LINESLIP_NO] = @LineslipNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        INSERT INTO dbo.AUDIT_LOG (TABLE_NAME, KEY_VALUE, USER_ID, LOGGED_AT)
        VALUES (N'EMEA_LIABILITY_LINESLIP', @LineslipNo, @UserId, SYSUTCDATETIME());
        COMMIT TRANSACTION;
    END TRY
    BEGIN CATCH
        IF @@TRANCOUNT > 0 ROLLBACK TRANSACTION;
        THROW;
    END CATCH
END
GO
