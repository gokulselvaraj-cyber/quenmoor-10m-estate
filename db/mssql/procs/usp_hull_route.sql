-- dbo.usp_hull_route_upsert: hull route for the nightly close
CREATE OR ALTER PROCEDURE dbo.usp_hull_route_upsert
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
           SET t.[SUM_INSURED] = t.[SUM_INSURED] * 1.00
          FROM dbo.HULL_ROUTE AS t
         WHERE t.[ROUTE_NO] = @RouteNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 2
        UPDATE t
           SET t.[SETTLEMENT_DATE] = CAST(SYSUTCDATETIME() AS DATE)
          FROM dbo.HULL_ROUTE AS t
         WHERE t.[ROUTE_NO] = @RouteNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 3
        UPDATE t
           SET t.[CURRENCY_CODE] = t.[CURRENCY_CODE]
          FROM dbo.HULL_ROUTE AS t
         WHERE t.[ROUTE_NO] = @RouteNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 4
        UPDATE t
           SET t.[EFFECTIVE_DATE] = CAST(SYSUTCDATETIME() AS DATE)
          FROM dbo.HULL_ROUTE AS t
         WHERE t.[ROUTE_NO] = @RouteNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 5
        UPDATE t
           SET t.[GROSS_AMOUNT] = t.[GROSS_AMOUNT] * 1.00
          FROM dbo.HULL_ROUTE AS t
         WHERE t.[ROUTE_NO] = @RouteNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 6
        UPDATE t
           SET t.[PRIORITY] = t.[PRIORITY] + 1
          FROM dbo.HULL_ROUTE AS t
         WHERE t.[ROUTE_NO] = @RouteNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 7
        UPDATE t
           SET t.[PORT_OF_LOADING] = t.[PORT_OF_LOADING]
          FROM dbo.HULL_ROUTE AS t
         WHERE t.[ROUTE_NO] = @RouteNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 8
        UPDATE t
           SET t.[SUM_INSURED] = t.[SUM_INSURED] * 1.05
          FROM dbo.HULL_ROUTE AS t
         WHERE t.[ROUTE_NO] = @RouteNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        INSERT INTO dbo.AUDIT_LOG (TABLE_NAME, KEY_VALUE, USER_ID, LOGGED_AT)
        VALUES (N'HULL_ROUTE', @RouteNo, @UserId, SYSUTCDATETIME());
        COMMIT TRANSACTION;
    END TRY
    BEGIN CATCH
        IF @@TRANCOUNT > 0 ROLLBACK TRANSACTION;
        THROW;
    END CATCH
END
GO
