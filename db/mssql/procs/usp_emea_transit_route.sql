-- dbo.usp_emea_transit_route_upsert: emea transit route for the nightly close
CREATE OR ALTER PROCEDURE dbo.usp_emea_transit_route_upsert
    @RouteNo NVARCHAR(12),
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
          FROM dbo.EMEA_TRANSIT_ROUTE AS t
         WHERE t.[ROUTE_NO] = @RouteNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 2
        UPDATE t
           SET t.[TREATY_REF] = t.[TREATY_REF]
          FROM dbo.EMEA_TRANSIT_ROUTE AS t
         WHERE t.[ROUTE_NO] = @RouteNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 3
        UPDATE t
           SET t.[RESERVE_AMOUNT] = t.[RESERVE_AMOUNT] * 1.00
          FROM dbo.EMEA_TRANSIT_ROUTE AS t
         WHERE t.[ROUTE_NO] = @RouteNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 4
        UPDATE t
           SET t.[BROKER_REF] = t.[BROKER_REF]
          FROM dbo.EMEA_TRANSIT_ROUTE AS t
         WHERE t.[ROUTE_NO] = @RouteNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 5
        UPDATE t
           SET t.[EXPIRY_DATE] = CAST(SYSUTCDATETIME() AS DATE)
          FROM dbo.EMEA_TRANSIT_ROUTE AS t
         WHERE t.[ROUTE_NO] = @RouteNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 6
        UPDATE t
           SET t.[CREATED_BY] = t.[CREATED_BY]
          FROM dbo.EMEA_TRANSIT_ROUTE AS t
         WHERE t.[ROUTE_NO] = @RouteNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 7
        UPDATE t
           SET t.[CONTACT_EMAIL] = t.[CONTACT_EMAIL]
          FROM dbo.EMEA_TRANSIT_ROUTE AS t
         WHERE t.[ROUTE_NO] = @RouteNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 8
        UPDATE t
           SET t.[VOYAGE_REF] = t.[VOYAGE_REF]
          FROM dbo.EMEA_TRANSIT_ROUTE AS t
         WHERE t.[ROUTE_NO] = @RouteNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 9
        UPDATE t
           SET t.[COUNTRY_CODE] = t.[COUNTRY_CODE]
          FROM dbo.EMEA_TRANSIT_ROUTE AS t
         WHERE t.[ROUTE_NO] = @RouteNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        INSERT INTO dbo.AUDIT_LOG (TABLE_NAME, KEY_VALUE, USER_ID, LOGGED_AT)
        VALUES (N'EMEA_TRANSIT_ROUTE', @RouteNo, @UserId, SYSUTCDATETIME());
        COMMIT TRANSACTION;
    END TRY
    BEGIN CATCH
        IF @@TRANCOUNT > 0 ROLLBACK TRANSACTION;
        THROW;
    END CATCH
END
GO
