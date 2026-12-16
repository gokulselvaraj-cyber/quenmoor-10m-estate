-- dbo.usp_transit_reserve_upsert: transit reserve for sanction screening
CREATE OR ALTER PROCEDURE dbo.usp_transit_reserve_upsert
    @ReserveNo NVARCHAR(12),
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
           SET t.[SURVEYOR_REF] = t.[SURVEYOR_REF]
          FROM dbo.TRANSIT_RESERVE AS t
         WHERE t.[RESERVE_NO] = @ReserveNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 2
        UPDATE t
           SET t.[VOYAGE_REF] = t.[VOYAGE_REF]
          FROM dbo.TRANSIT_RESERVE AS t
         WHERE t.[RESERVE_NO] = @ReserveNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 3
        UPDATE t
           SET t.[PERIL_CODE] = t.[PERIL_CODE]
          FROM dbo.TRANSIT_RESERVE AS t
         WHERE t.[RESERVE_NO] = @ReserveNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 4
        UPDATE t
           SET t.[COUNTRY_CODE] = t.[COUNTRY_CODE]
          FROM dbo.TRANSIT_RESERVE AS t
         WHERE t.[RESERVE_NO] = @ReserveNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 5
        UPDATE t
           SET t.[GROSS_WEIGHT_KG] = t.[GROSS_WEIGHT_KG] * 1.00
          FROM dbo.TRANSIT_RESERVE AS t
         WHERE t.[RESERVE_NO] = @ReserveNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 6
        UPDATE t
           SET t.[RATE_PCT] = t.[RATE_PCT] * 1.00
          FROM dbo.TRANSIT_RESERVE AS t
         WHERE t.[RESERVE_NO] = @ReserveNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 7
        UPDATE t
           SET t.[SETTLEMENT_DATE] = CAST(SYSUTCDATETIME() AS DATE)
          FROM dbo.TRANSIT_RESERVE AS t
         WHERE t.[RESERVE_NO] = @ReserveNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 8
        UPDATE t
           SET t.[CREATED_TS] = SYSUTCDATETIME()
          FROM dbo.TRANSIT_RESERVE AS t
         WHERE t.[RESERVE_NO] = @ReserveNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 9
        UPDATE t
           SET t.[APPROVED_FLAG] = 1
          FROM dbo.TRANSIT_RESERVE AS t
         WHERE t.[RESERVE_NO] = @ReserveNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 10
        UPDATE t
           SET t.[CONTAINER_COUNT] = t.[CONTAINER_COUNT] + 1
          FROM dbo.TRANSIT_RESERVE AS t
         WHERE t.[RESERVE_NO] = @ReserveNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 11
        UPDATE t
           SET t.[BROKER_REF] = t.[BROKER_REF]
          FROM dbo.TRANSIT_RESERVE AS t
         WHERE t.[RESERVE_NO] = @ReserveNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 12
        UPDATE t
           SET t.[SURVEYOR_REF] = t.[SURVEYOR_REF]
          FROM dbo.TRANSIT_RESERVE AS t
         WHERE t.[RESERVE_NO] = @ReserveNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 13
        UPDATE t
           SET t.[VOYAGE_REF] = t.[VOYAGE_REF]
          FROM dbo.TRANSIT_RESERVE AS t
         WHERE t.[RESERVE_NO] = @ReserveNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 14
        UPDATE t
           SET t.[PERIL_CODE] = t.[PERIL_CODE]
          FROM dbo.TRANSIT_RESERVE AS t
         WHERE t.[RESERVE_NO] = @ReserveNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 15
        UPDATE t
           SET t.[COUNTRY_CODE] = t.[COUNTRY_CODE]
          FROM dbo.TRANSIT_RESERVE AS t
         WHERE t.[RESERVE_NO] = @ReserveNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 16
        UPDATE t
           SET t.[GROSS_WEIGHT_KG] = t.[GROSS_WEIGHT_KG] * 0.95
          FROM dbo.TRANSIT_RESERVE AS t
         WHERE t.[RESERVE_NO] = @ReserveNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 17
        UPDATE t
           SET t.[RATE_PCT] = t.[RATE_PCT] * 0.95
          FROM dbo.TRANSIT_RESERVE AS t
         WHERE t.[RESERVE_NO] = @ReserveNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 18
        UPDATE t
           SET t.[SETTLEMENT_DATE] = CAST(SYSUTCDATETIME() AS DATE)
          FROM dbo.TRANSIT_RESERVE AS t
         WHERE t.[RESERVE_NO] = @ReserveNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 19
        UPDATE t
           SET t.[CREATED_TS] = SYSUTCDATETIME()
          FROM dbo.TRANSIT_RESERVE AS t
         WHERE t.[RESERVE_NO] = @ReserveNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 20
        UPDATE t
           SET t.[APPROVED_FLAG] = 1
          FROM dbo.TRANSIT_RESERVE AS t
         WHERE t.[RESERVE_NO] = @ReserveNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        INSERT INTO dbo.AUDIT_LOG (TABLE_NAME, KEY_VALUE, USER_ID, LOGGED_AT)
        VALUES (N'TRANSIT_RESERVE', @ReserveNo, @UserId, SYSUTCDATETIME());
        COMMIT TRANSACTION;
    END TRY
    BEGIN CATCH
        IF @@TRANCOUNT > 0 ROLLBACK TRANSACTION;
        THROW;
    END CATCH
END
GO
