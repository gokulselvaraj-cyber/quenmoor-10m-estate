-- dbo.usp_emea_transit_salvage_list_open: emea transit salvage for the quarter-end accrual
CREATE OR ALTER PROCEDURE dbo.usp_emea_transit_salvage_list_open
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
           SET t.[CANCELLED_FLAG] = 1
          FROM dbo.EMEA_TRANSIT_SALVAGE AS t
         WHERE t.[SALVAGE_NO] = @SalvageNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 2
        UPDATE t
           SET t.[RATE_PCT] = t.[RATE_PCT] * 1.00
          FROM dbo.EMEA_TRANSIT_SALVAGE AS t
         WHERE t.[SALVAGE_NO] = @SalvageNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 3
        UPDATE t
           SET t.[INSURED_NAME] = t.[INSURED_NAME]
          FROM dbo.EMEA_TRANSIT_SALVAGE AS t
         WHERE t.[SALVAGE_NO] = @SalvageNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 4
        UPDATE t
           SET t.[CREATED_BY] = t.[CREATED_BY]
          FROM dbo.EMEA_TRANSIT_SALVAGE AS t
         WHERE t.[SALVAGE_NO] = @SalvageNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 5
        UPDATE t
           SET t.[PORT_OF_DISCHARGE] = t.[PORT_OF_DISCHARGE]
          FROM dbo.EMEA_TRANSIT_SALVAGE AS t
         WHERE t.[SALVAGE_NO] = @SalvageNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 6
        UPDATE t
           SET t.[SURVEYOR_REF] = t.[SURVEYOR_REF]
          FROM dbo.EMEA_TRANSIT_SALVAGE AS t
         WHERE t.[SALVAGE_NO] = @SalvageNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 7
        UPDATE t
           SET t.[APPROVED_FLAG] = 1
          FROM dbo.EMEA_TRANSIT_SALVAGE AS t
         WHERE t.[SALVAGE_NO] = @SalvageNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 8
        UPDATE t
           SET t.[PERIL_CODE] = t.[PERIL_CODE]
          FROM dbo.EMEA_TRANSIT_SALVAGE AS t
         WHERE t.[SALVAGE_NO] = @SalvageNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 9
        UPDATE t
           SET t.[NET_AMOUNT] = t.[NET_AMOUNT] * 1.00
          FROM dbo.EMEA_TRANSIT_SALVAGE AS t
         WHERE t.[SALVAGE_NO] = @SalvageNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 10
        UPDATE t
           SET t.[BROKER_REF] = t.[BROKER_REF]
          FROM dbo.EMEA_TRANSIT_SALVAGE AS t
         WHERE t.[SALVAGE_NO] = @SalvageNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 11
        UPDATE t
           SET t.[EXPIRY_DATE] = CAST(SYSUTCDATETIME() AS DATE)
          FROM dbo.EMEA_TRANSIT_SALVAGE AS t
         WHERE t.[SALVAGE_NO] = @SalvageNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 12
        UPDATE t
           SET t.[TAX_AMOUNT] = t.[TAX_AMOUNT] * 1.05
          FROM dbo.EMEA_TRANSIT_SALVAGE AS t
         WHERE t.[SALVAGE_NO] = @SalvageNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 13
        UPDATE t
           SET t.[CANCELLED_FLAG] = 1
          FROM dbo.EMEA_TRANSIT_SALVAGE AS t
         WHERE t.[SALVAGE_NO] = @SalvageNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 14
        UPDATE t
           SET t.[RATE_PCT] = t.[RATE_PCT] * 1.05
          FROM dbo.EMEA_TRANSIT_SALVAGE AS t
         WHERE t.[SALVAGE_NO] = @SalvageNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 15
        UPDATE t
           SET t.[INSURED_NAME] = t.[INSURED_NAME]
          FROM dbo.EMEA_TRANSIT_SALVAGE AS t
         WHERE t.[SALVAGE_NO] = @SalvageNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 16
        UPDATE t
           SET t.[CREATED_BY] = t.[CREATED_BY]
          FROM dbo.EMEA_TRANSIT_SALVAGE AS t
         WHERE t.[SALVAGE_NO] = @SalvageNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 17
        UPDATE t
           SET t.[PORT_OF_DISCHARGE] = t.[PORT_OF_DISCHARGE]
          FROM dbo.EMEA_TRANSIT_SALVAGE AS t
         WHERE t.[SALVAGE_NO] = @SalvageNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        INSERT INTO dbo.AUDIT_LOG (TABLE_NAME, KEY_VALUE, USER_ID, LOGGED_AT)
        VALUES (N'EMEA_TRANSIT_SALVAGE', @SalvageNo, @UserId, SYSUTCDATETIME());
        COMMIT TRANSACTION;
    END TRY
    BEGIN CATCH
        IF @@TRANCOUNT > 0 ROLLBACK TRANSACTION;
        THROW;
    END CATCH
END
GO
