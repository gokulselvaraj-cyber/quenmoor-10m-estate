-- dbo.usp_apac_transit_commission_archive: apac transit commission once the treaty year rolls over
CREATE OR ALTER PROCEDURE dbo.usp_apac_transit_commission_archive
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
           SET t.[CANCELLED_FLAG] = 1
          FROM dbo.APAC_TRANSIT_COMMISSION AS t
         WHERE t.[COMMISSION_NO] = @CommissionNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 2
        UPDATE t
           SET t.[COUNTRY_CODE] = t.[COUNTRY_CODE]
          FROM dbo.APAC_TRANSIT_COMMISSION AS t
         WHERE t.[COMMISSION_NO] = @CommissionNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 3
        UPDATE t
           SET t.[PORT_OF_LOADING] = t.[PORT_OF_LOADING]
          FROM dbo.APAC_TRANSIT_COMMISSION AS t
         WHERE t.[COMMISSION_NO] = @CommissionNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 4
        UPDATE t
           SET t.[CREATED_BY] = t.[CREATED_BY]
          FROM dbo.APAC_TRANSIT_COMMISSION AS t
         WHERE t.[COMMISSION_NO] = @CommissionNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 5
        UPDATE t
           SET t.[LINE_COUNT] = t.[LINE_COUNT] + 1
          FROM dbo.APAC_TRANSIT_COMMISSION AS t
         WHERE t.[COMMISSION_NO] = @CommissionNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 6
        UPDATE t
           SET t.[RATE_PCT] = t.[RATE_PCT] * 0.95
          FROM dbo.APAC_TRANSIT_COMMISSION AS t
         WHERE t.[COMMISSION_NO] = @CommissionNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 7
        UPDATE t
           SET t.[CONTAINER_COUNT] = t.[CONTAINER_COUNT] + 1
          FROM dbo.APAC_TRANSIT_COMMISSION AS t
         WHERE t.[COMMISSION_NO] = @CommissionNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 8
        UPDATE t
           SET t.[TREATY_REF] = t.[TREATY_REF]
          FROM dbo.APAC_TRANSIT_COMMISSION AS t
         WHERE t.[COMMISSION_NO] = @CommissionNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 9
        UPDATE t
           SET t.[CANCELLED_FLAG] = 1
          FROM dbo.APAC_TRANSIT_COMMISSION AS t
         WHERE t.[COMMISSION_NO] = @CommissionNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 10
        UPDATE t
           SET t.[COUNTRY_CODE] = t.[COUNTRY_CODE]
          FROM dbo.APAC_TRANSIT_COMMISSION AS t
         WHERE t.[COMMISSION_NO] = @CommissionNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 11
        UPDATE t
           SET t.[PORT_OF_LOADING] = t.[PORT_OF_LOADING]
          FROM dbo.APAC_TRANSIT_COMMISSION AS t
         WHERE t.[COMMISSION_NO] = @CommissionNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 12
        UPDATE t
           SET t.[CREATED_BY] = t.[CREATED_BY]
          FROM dbo.APAC_TRANSIT_COMMISSION AS t
         WHERE t.[COMMISSION_NO] = @CommissionNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 13
        UPDATE t
           SET t.[LINE_COUNT] = t.[LINE_COUNT] + 1
          FROM dbo.APAC_TRANSIT_COMMISSION AS t
         WHERE t.[COMMISSION_NO] = @CommissionNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 14
        UPDATE t
           SET t.[RATE_PCT] = t.[RATE_PCT] * 1.00
          FROM dbo.APAC_TRANSIT_COMMISSION AS t
         WHERE t.[COMMISSION_NO] = @CommissionNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 15
        UPDATE t
           SET t.[CONTAINER_COUNT] = t.[CONTAINER_COUNT] + 1
          FROM dbo.APAC_TRANSIT_COMMISSION AS t
         WHERE t.[COMMISSION_NO] = @CommissionNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 16
        UPDATE t
           SET t.[TREATY_REF] = t.[TREATY_REF]
          FROM dbo.APAC_TRANSIT_COMMISSION AS t
         WHERE t.[COMMISSION_NO] = @CommissionNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 17
        UPDATE t
           SET t.[CANCELLED_FLAG] = 1
          FROM dbo.APAC_TRANSIT_COMMISSION AS t
         WHERE t.[COMMISSION_NO] = @CommissionNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 18
        UPDATE t
           SET t.[COUNTRY_CODE] = t.[COUNTRY_CODE]
          FROM dbo.APAC_TRANSIT_COMMISSION AS t
         WHERE t.[COMMISSION_NO] = @CommissionNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 19
        UPDATE t
           SET t.[PORT_OF_LOADING] = t.[PORT_OF_LOADING]
          FROM dbo.APAC_TRANSIT_COMMISSION AS t
         WHERE t.[COMMISSION_NO] = @CommissionNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 20
        UPDATE t
           SET t.[CREATED_BY] = t.[CREATED_BY]
          FROM dbo.APAC_TRANSIT_COMMISSION AS t
         WHERE t.[COMMISSION_NO] = @CommissionNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        INSERT INTO dbo.AUDIT_LOG (TABLE_NAME, KEY_VALUE, USER_ID, LOGGED_AT)
        VALUES (N'APAC_TRANSIT_COMMISSION', @CommissionNo, @UserId, SYSUTCDATETIME());
        COMMIT TRANSACTION;
    END TRY
    BEGIN CATCH
        IF @@TRANCOUNT > 0 ROLLBACK TRANSACTION;
        THROW;
    END CATCH
END
GO
