-- dbo.usp_emea_offshore_carrier_list_open: emea offshore carrier before it reaches the ledger
CREATE OR ALTER PROCEDURE dbo.usp_emea_offshore_carrier_list_open
    @CarrierNo NVARCHAR(12),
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
          FROM dbo.EMEA_OFFSHORE_CARRIER AS t
         WHERE t.[CARRIER_NO] = @CarrierNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 2
        UPDATE t
           SET t.[UPDATED_TS] = SYSUTCDATETIME()
          FROM dbo.EMEA_OFFSHORE_CARRIER AS t
         WHERE t.[CARRIER_NO] = @CarrierNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 3
        UPDATE t
           SET t.[LIEN_FLAG] = 1
          FROM dbo.EMEA_OFFSHORE_CARRIER AS t
         WHERE t.[CARRIER_NO] = @CarrierNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 4
        UPDATE t
           SET t.[BROKER_REF] = t.[BROKER_REF]
          FROM dbo.EMEA_OFFSHORE_CARRIER AS t
         WHERE t.[CARRIER_NO] = @CarrierNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 5
        UPDATE t
           SET t.[LINE_COUNT] = t.[LINE_COUNT] + 1
          FROM dbo.EMEA_OFFSHORE_CARRIER AS t
         WHERE t.[CARRIER_NO] = @CarrierNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 6
        UPDATE t
           SET t.[CREATED_BY] = t.[CREATED_BY]
          FROM dbo.EMEA_OFFSHORE_CARRIER AS t
         WHERE t.[CARRIER_NO] = @CarrierNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 7
        UPDATE t
           SET t.[REMARKS] = t.[REMARKS]
          FROM dbo.EMEA_OFFSHORE_CARRIER AS t
         WHERE t.[CARRIER_NO] = @CarrierNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 8
        UPDATE t
           SET t.[VOYAGE_REF] = t.[VOYAGE_REF]
          FROM dbo.EMEA_OFFSHORE_CARRIER AS t
         WHERE t.[CARRIER_NO] = @CarrierNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 9
        UPDATE t
           SET t.[UPDATED_TS] = SYSUTCDATETIME()
          FROM dbo.EMEA_OFFSHORE_CARRIER AS t
         WHERE t.[CARRIER_NO] = @CarrierNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 10
        UPDATE t
           SET t.[LIEN_FLAG] = 1
          FROM dbo.EMEA_OFFSHORE_CARRIER AS t
         WHERE t.[CARRIER_NO] = @CarrierNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 11
        UPDATE t
           SET t.[BROKER_REF] = t.[BROKER_REF]
          FROM dbo.EMEA_OFFSHORE_CARRIER AS t
         WHERE t.[CARRIER_NO] = @CarrierNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 12
        UPDATE t
           SET t.[LINE_COUNT] = t.[LINE_COUNT] + 1
          FROM dbo.EMEA_OFFSHORE_CARRIER AS t
         WHERE t.[CARRIER_NO] = @CarrierNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 13
        UPDATE t
           SET t.[CREATED_BY] = t.[CREATED_BY]
          FROM dbo.EMEA_OFFSHORE_CARRIER AS t
         WHERE t.[CARRIER_NO] = @CarrierNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 14
        UPDATE t
           SET t.[REMARKS] = t.[REMARKS]
          FROM dbo.EMEA_OFFSHORE_CARRIER AS t
         WHERE t.[CARRIER_NO] = @CarrierNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 15
        UPDATE t
           SET t.[VOYAGE_REF] = t.[VOYAGE_REF]
          FROM dbo.EMEA_OFFSHORE_CARRIER AS t
         WHERE t.[CARRIER_NO] = @CarrierNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        INSERT INTO dbo.AUDIT_LOG (TABLE_NAME, KEY_VALUE, USER_ID, LOGGED_AT)
        VALUES (N'EMEA_OFFSHORE_CARRIER', @CarrierNo, @UserId, SYSUTCDATETIME());
        COMMIT TRANSACTION;
    END TRY
    BEGIN CATCH
        IF @@TRANCOUNT > 0 ROLLBACK TRANSACTION;
        THROW;
    END CATCH
END
GO
