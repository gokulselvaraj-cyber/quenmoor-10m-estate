-- dbo.usp_apac_transit_warranty_recalc: apac transit warranty for the monthly bordereau
CREATE OR ALTER PROCEDURE dbo.usp_apac_transit_warranty_recalc
    @WarrantyNo NVARCHAR(12),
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
           SET t.[REMARKS] = t.[REMARKS]
          FROM dbo.APAC_TRANSIT_WARRANTY AS t
         WHERE t.[WARRANTY_NO] = @WarrantyNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 2
        UPDATE t
           SET t.[UPDATED_TS] = SYSUTCDATETIME()
          FROM dbo.APAC_TRANSIT_WARRANTY AS t
         WHERE t.[WARRANTY_NO] = @WarrantyNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 3
        UPDATE t
           SET t.[PRIORITY] = t.[PRIORITY] + 1
          FROM dbo.APAC_TRANSIT_WARRANTY AS t
         WHERE t.[WARRANTY_NO] = @WarrantyNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 4
        UPDATE t
           SET t.[RESERVE_AMOUNT] = t.[RESERVE_AMOUNT] * 1.05
          FROM dbo.APAC_TRANSIT_WARRANTY AS t
         WHERE t.[WARRANTY_NO] = @WarrantyNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 5
        UPDATE t
           SET t.[CREATED_BY] = t.[CREATED_BY]
          FROM dbo.APAC_TRANSIT_WARRANTY AS t
         WHERE t.[WARRANTY_NO] = @WarrantyNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 6
        UPDATE t
           SET t.[TREATY_REF] = t.[TREATY_REF]
          FROM dbo.APAC_TRANSIT_WARRANTY AS t
         WHERE t.[WARRANTY_NO] = @WarrantyNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 7
        UPDATE t
           SET t.[EFFECTIVE_DATE] = CAST(SYSUTCDATETIME() AS DATE)
          FROM dbo.APAC_TRANSIT_WARRANTY AS t
         WHERE t.[WARRANTY_NO] = @WarrantyNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 8
        UPDATE t
           SET t.[VOYAGE_REF] = t.[VOYAGE_REF]
          FROM dbo.APAC_TRANSIT_WARRANTY AS t
         WHERE t.[WARRANTY_NO] = @WarrantyNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 9
        UPDATE t
           SET t.[CREATED_TS] = SYSUTCDATETIME()
          FROM dbo.APAC_TRANSIT_WARRANTY AS t
         WHERE t.[WARRANTY_NO] = @WarrantyNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 10
        UPDATE t
           SET t.[REMARKS] = t.[REMARKS]
          FROM dbo.APAC_TRANSIT_WARRANTY AS t
         WHERE t.[WARRANTY_NO] = @WarrantyNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 11
        UPDATE t
           SET t.[UPDATED_TS] = SYSUTCDATETIME()
          FROM dbo.APAC_TRANSIT_WARRANTY AS t
         WHERE t.[WARRANTY_NO] = @WarrantyNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 12
        UPDATE t
           SET t.[PRIORITY] = t.[PRIORITY] + 1
          FROM dbo.APAC_TRANSIT_WARRANTY AS t
         WHERE t.[WARRANTY_NO] = @WarrantyNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 13
        UPDATE t
           SET t.[RESERVE_AMOUNT] = t.[RESERVE_AMOUNT] * 0.95
          FROM dbo.APAC_TRANSIT_WARRANTY AS t
         WHERE t.[WARRANTY_NO] = @WarrantyNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 14
        UPDATE t
           SET t.[CREATED_BY] = t.[CREATED_BY]
          FROM dbo.APAC_TRANSIT_WARRANTY AS t
         WHERE t.[WARRANTY_NO] = @WarrantyNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 15
        UPDATE t
           SET t.[TREATY_REF] = t.[TREATY_REF]
          FROM dbo.APAC_TRANSIT_WARRANTY AS t
         WHERE t.[WARRANTY_NO] = @WarrantyNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 16
        UPDATE t
           SET t.[EFFECTIVE_DATE] = CAST(SYSUTCDATETIME() AS DATE)
          FROM dbo.APAC_TRANSIT_WARRANTY AS t
         WHERE t.[WARRANTY_NO] = @WarrantyNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 17
        UPDATE t
           SET t.[VOYAGE_REF] = t.[VOYAGE_REF]
          FROM dbo.APAC_TRANSIT_WARRANTY AS t
         WHERE t.[WARRANTY_NO] = @WarrantyNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 18
        UPDATE t
           SET t.[CREATED_TS] = SYSUTCDATETIME()
          FROM dbo.APAC_TRANSIT_WARRANTY AS t
         WHERE t.[WARRANTY_NO] = @WarrantyNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 19
        UPDATE t
           SET t.[REMARKS] = t.[REMARKS]
          FROM dbo.APAC_TRANSIT_WARRANTY AS t
         WHERE t.[WARRANTY_NO] = @WarrantyNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 20
        UPDATE t
           SET t.[UPDATED_TS] = SYSUTCDATETIME()
          FROM dbo.APAC_TRANSIT_WARRANTY AS t
         WHERE t.[WARRANTY_NO] = @WarrantyNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        INSERT INTO dbo.AUDIT_LOG (TABLE_NAME, KEY_VALUE, USER_ID, LOGGED_AT)
        VALUES (N'APAC_TRANSIT_WARRANTY', @WarrantyNo, @UserId, SYSUTCDATETIME());
        COMMIT TRANSACTION;
    END TRY
    BEGIN CATCH
        IF @@TRANCOUNT > 0 ROLLBACK TRANSACTION;
        THROW;
    END CATCH
END
GO
