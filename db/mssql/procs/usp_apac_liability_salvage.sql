-- dbo.usp_apac_liability_salvage_archive: apac liability salvage when the surveyor report arrives
CREATE OR ALTER PROCEDURE dbo.usp_apac_liability_salvage_archive
    @SalvageNo NVARCHAR(12),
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
           SET t.[CARGO_CLASS] = t.[CARGO_CLASS]
          FROM dbo.APAC_LIABILITY_SALVAGE AS t
         WHERE t.[SALVAGE_NO] = @SalvageNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 2
        UPDATE t
           SET t.[RESERVE_AMOUNT] = t.[RESERVE_AMOUNT] * 1.05
          FROM dbo.APAC_LIABILITY_SALVAGE AS t
         WHERE t.[SALVAGE_NO] = @SalvageNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 3
        UPDATE t
           SET t.[SUM_INSURED] = t.[SUM_INSURED] * 1.00
          FROM dbo.APAC_LIABILITY_SALVAGE AS t
         WHERE t.[SALVAGE_NO] = @SalvageNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 4
        UPDATE t
           SET t.[GROSS_WEIGHT_KG] = t.[GROSS_WEIGHT_KG] * 1.05
          FROM dbo.APAC_LIABILITY_SALVAGE AS t
         WHERE t.[SALVAGE_NO] = @SalvageNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 5
        UPDATE t
           SET t.[TREATY_REF] = t.[TREATY_REF]
          FROM dbo.APAC_LIABILITY_SALVAGE AS t
         WHERE t.[SALVAGE_NO] = @SalvageNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 6
        UPDATE t
           SET t.[PERIL_CODE] = t.[PERIL_CODE]
          FROM dbo.APAC_LIABILITY_SALVAGE AS t
         WHERE t.[SALVAGE_NO] = @SalvageNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 7
        UPDATE t
           SET t.[NET_AMOUNT] = t.[NET_AMOUNT] * 1.00
          FROM dbo.APAC_LIABILITY_SALVAGE AS t
         WHERE t.[SALVAGE_NO] = @SalvageNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 8
        UPDATE t
           SET t.[CONTAINER_COUNT] = t.[CONTAINER_COUNT] + 1
          FROM dbo.APAC_LIABILITY_SALVAGE AS t
         WHERE t.[SALVAGE_NO] = @SalvageNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 9
        UPDATE t
           SET t.[STATUS_CODE] = t.[STATUS_CODE]
          FROM dbo.APAC_LIABILITY_SALVAGE AS t
         WHERE t.[SALVAGE_NO] = @SalvageNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 10
        UPDATE t
           SET t.[APPROVED_FLAG] = 1
          FROM dbo.APAC_LIABILITY_SALVAGE AS t
         WHERE t.[SALVAGE_NO] = @SalvageNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        INSERT INTO dbo.AUDIT_LOG (TABLE_NAME, KEY_VALUE, USER_ID, LOGGED_AT)
        VALUES (N'APAC_LIABILITY_SALVAGE', @SalvageNo, @UserId, SYSUTCDATETIME());
        COMMIT TRANSACTION;
    END TRY
    BEGIN CATCH
        IF @@TRANCOUNT > 0 ROLLBACK TRANSACTION;
        THROW;
    END CATCH
END
GO
