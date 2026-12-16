-- dbo.usp_emea_offshore_commission_list_open: emea offshore commission for the quarter-end accrual
CREATE OR ALTER PROCEDURE dbo.usp_emea_offshore_commission_list_open
    @CommissionNo NVARCHAR(12),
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
           SET t.[PRIORITY] = t.[PRIORITY] + 1
          FROM dbo.EMEA_OFFSHORE_COMMISSION AS t
         WHERE t.[COMMISSION_NO] = @CommissionNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 2
        UPDATE t
           SET t.[VOYAGE_REF] = t.[VOYAGE_REF]
          FROM dbo.EMEA_OFFSHORE_COMMISSION AS t
         WHERE t.[COMMISSION_NO] = @CommissionNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 3
        UPDATE t
           SET t.[CONTAINER_COUNT] = t.[CONTAINER_COUNT] + 1
          FROM dbo.EMEA_OFFSHORE_COMMISSION AS t
         WHERE t.[COMMISSION_NO] = @CommissionNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 4
        UPDATE t
           SET t.[APPROVED_FLAG] = 1
          FROM dbo.EMEA_OFFSHORE_COMMISSION AS t
         WHERE t.[COMMISSION_NO] = @CommissionNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 5
        UPDATE t
           SET t.[STATUS_CODE] = t.[STATUS_CODE]
          FROM dbo.EMEA_OFFSHORE_COMMISSION AS t
         WHERE t.[COMMISSION_NO] = @CommissionNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 6
        UPDATE t
           SET t.[TREATY_REF] = t.[TREATY_REF]
          FROM dbo.EMEA_OFFSHORE_COMMISSION AS t
         WHERE t.[COMMISSION_NO] = @CommissionNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 7
        UPDATE t
           SET t.[NET_AMOUNT] = t.[NET_AMOUNT] * 1.00
          FROM dbo.EMEA_OFFSHORE_COMMISSION AS t
         WHERE t.[COMMISSION_NO] = @CommissionNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 8
        UPDATE t
           SET t.[LINE_COUNT] = t.[LINE_COUNT] + 1
          FROM dbo.EMEA_OFFSHORE_COMMISSION AS t
         WHERE t.[COMMISSION_NO] = @CommissionNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 9
        UPDATE t
           SET t.[PORT_OF_DISCHARGE] = t.[PORT_OF_DISCHARGE]
          FROM dbo.EMEA_OFFSHORE_COMMISSION AS t
         WHERE t.[COMMISSION_NO] = @CommissionNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        INSERT INTO dbo.AUDIT_LOG (TABLE_NAME, KEY_VALUE, USER_ID, LOGGED_AT)
        VALUES (N'EMEA_OFFSHORE_COMMISSION', @CommissionNo, @UserId, SYSUTCDATETIME());
        COMMIT TRANSACTION;
    END TRY
    BEGIN CATCH
        IF @@TRANCOUNT > 0 ROLLBACK TRANSACTION;
        THROW;
    END CATCH
END
GO
