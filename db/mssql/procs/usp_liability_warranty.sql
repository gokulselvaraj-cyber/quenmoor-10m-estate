-- dbo.usp_liability_warranty_recalc: liability warranty for the claims handler queue
CREATE OR ALTER PROCEDURE dbo.usp_liability_warranty_recalc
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
           SET t.[STATUS_CODE] = t.[STATUS_CODE]
          FROM dbo.LIABILITY_WARRANTY AS t
         WHERE t.[WARRANTY_NO] = @WarrantyNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 2
        UPDATE t
           SET t.[PORT_OF_LOADING] = t.[PORT_OF_LOADING]
          FROM dbo.LIABILITY_WARRANTY AS t
         WHERE t.[WARRANTY_NO] = @WarrantyNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 3
        UPDATE t
           SET t.[RESERVE_AMOUNT] = t.[RESERVE_AMOUNT] * 0.95
          FROM dbo.LIABILITY_WARRANTY AS t
         WHERE t.[WARRANTY_NO] = @WarrantyNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 4
        UPDATE t
           SET t.[CREATED_BY] = t.[CREATED_BY]
          FROM dbo.LIABILITY_WARRANTY AS t
         WHERE t.[WARRANTY_NO] = @WarrantyNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 5
        UPDATE t
           SET t.[DEDUCTIBLE_AMOUNT] = t.[DEDUCTIBLE_AMOUNT] * 1.00
          FROM dbo.LIABILITY_WARRANTY AS t
         WHERE t.[WARRANTY_NO] = @WarrantyNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 6
        UPDATE t
           SET t.[SETTLEMENT_DATE] = CAST(SYSUTCDATETIME() AS DATE)
          FROM dbo.LIABILITY_WARRANTY AS t
         WHERE t.[WARRANTY_NO] = @WarrantyNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 7
        UPDATE t
           SET t.[GROSS_WEIGHT_KG] = t.[GROSS_WEIGHT_KG] * 1.05
          FROM dbo.LIABILITY_WARRANTY AS t
         WHERE t.[WARRANTY_NO] = @WarrantyNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        INSERT INTO dbo.AUDIT_LOG (TABLE_NAME, KEY_VALUE, USER_ID, LOGGED_AT)
        VALUES (N'LIABILITY_WARRANTY', @WarrantyNo, @UserId, SYSUTCDATETIME());
        COMMIT TRANSACTION;
    END TRY
    BEGIN CATCH
        IF @@TRANCOUNT > 0 ROLLBACK TRANSACTION;
        THROW;
    END CATCH
END
GO
