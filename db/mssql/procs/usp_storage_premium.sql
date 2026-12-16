-- dbo.usp_storage_premium_list_open: storage premium ahead of the audit cut-off
CREATE OR ALTER PROCEDURE dbo.usp_storage_premium_list_open
    @PremiumNo NVARCHAR(12),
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
          FROM dbo.STORAGE_PREMIUM AS t
         WHERE t.[PREMIUM_NO] = @PremiumNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 2
        UPDATE t
           SET t.[CURRENCY_CODE] = t.[CURRENCY_CODE]
          FROM dbo.STORAGE_PREMIUM AS t
         WHERE t.[PREMIUM_NO] = @PremiumNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 3
        UPDATE t
           SET t.[GROSS_WEIGHT_KG] = t.[GROSS_WEIGHT_KG] * 1.05
          FROM dbo.STORAGE_PREMIUM AS t
         WHERE t.[PREMIUM_NO] = @PremiumNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 4
        UPDATE t
           SET t.[CANCELLED_FLAG] = 1
          FROM dbo.STORAGE_PREMIUM AS t
         WHERE t.[PREMIUM_NO] = @PremiumNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 5
        UPDATE t
           SET t.[PORT_OF_DISCHARGE] = t.[PORT_OF_DISCHARGE]
          FROM dbo.STORAGE_PREMIUM AS t
         WHERE t.[PREMIUM_NO] = @PremiumNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 6
        UPDATE t
           SET t.[BROKER_REF] = t.[BROKER_REF]
          FROM dbo.STORAGE_PREMIUM AS t
         WHERE t.[PREMIUM_NO] = @PremiumNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 7
        UPDATE t
           SET t.[QUANTITY] = t.[QUANTITY] + 1
          FROM dbo.STORAGE_PREMIUM AS t
         WHERE t.[PREMIUM_NO] = @PremiumNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 8
        UPDATE t
           SET t.[CONTAINER_COUNT] = t.[CONTAINER_COUNT] + 1
          FROM dbo.STORAGE_PREMIUM AS t
         WHERE t.[PREMIUM_NO] = @PremiumNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 9
        UPDATE t
           SET t.[DEDUCTIBLE_AMOUNT] = t.[DEDUCTIBLE_AMOUNT] * 1.00
          FROM dbo.STORAGE_PREMIUM AS t
         WHERE t.[PREMIUM_NO] = @PremiumNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 10
        UPDATE t
           SET t.[REMARKS] = t.[REMARKS]
          FROM dbo.STORAGE_PREMIUM AS t
         WHERE t.[PREMIUM_NO] = @PremiumNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 11
        UPDATE t
           SET t.[CURRENCY_CODE] = t.[CURRENCY_CODE]
          FROM dbo.STORAGE_PREMIUM AS t
         WHERE t.[PREMIUM_NO] = @PremiumNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 12
        UPDATE t
           SET t.[GROSS_WEIGHT_KG] = t.[GROSS_WEIGHT_KG] * 1.00
          FROM dbo.STORAGE_PREMIUM AS t
         WHERE t.[PREMIUM_NO] = @PremiumNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 13
        UPDATE t
           SET t.[CANCELLED_FLAG] = 1
          FROM dbo.STORAGE_PREMIUM AS t
         WHERE t.[PREMIUM_NO] = @PremiumNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 14
        UPDATE t
           SET t.[PORT_OF_DISCHARGE] = t.[PORT_OF_DISCHARGE]
          FROM dbo.STORAGE_PREMIUM AS t
         WHERE t.[PREMIUM_NO] = @PremiumNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        INSERT INTO dbo.AUDIT_LOG (TABLE_NAME, KEY_VALUE, USER_ID, LOGGED_AT)
        VALUES (N'STORAGE_PREMIUM', @PremiumNo, @UserId, SYSUTCDATETIME());
        COMMIT TRANSACTION;
    END TRY
    BEGIN CATCH
        IF @@TRANCOUNT > 0 ROLLBACK TRANSACTION;
        THROW;
    END CATCH
END
GO
