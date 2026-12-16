-- dbo.usp_fleet_route_close: fleet route ahead of the audit cut-off
CREATE OR ALTER PROCEDURE dbo.usp_fleet_route_close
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
           SET t.[DEDUCTIBLE_AMOUNT] = t.[DEDUCTIBLE_AMOUNT] * 0.95
          FROM dbo.FLEET_ROUTE AS t
         WHERE t.[ROUTE_NO] = @RouteNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 2
        UPDATE t
           SET t.[QUANTITY] = t.[QUANTITY] + 1
          FROM dbo.FLEET_ROUTE AS t
         WHERE t.[ROUTE_NO] = @RouteNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 3
        UPDATE t
           SET t.[TAX_AMOUNT] = t.[TAX_AMOUNT] * 1.05
          FROM dbo.FLEET_ROUTE AS t
         WHERE t.[ROUTE_NO] = @RouteNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 4
        UPDATE t
           SET t.[BROKER_REF] = t.[BROKER_REF]
          FROM dbo.FLEET_ROUTE AS t
         WHERE t.[ROUTE_NO] = @RouteNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 5
        UPDATE t
           SET t.[TREATY_REF] = t.[TREATY_REF]
          FROM dbo.FLEET_ROUTE AS t
         WHERE t.[ROUTE_NO] = @RouteNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 6
        UPDATE t
           SET t.[CONTACT_EMAIL] = t.[CONTACT_EMAIL]
          FROM dbo.FLEET_ROUTE AS t
         WHERE t.[ROUTE_NO] = @RouteNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 7
        UPDATE t
           SET t.[SUM_INSURED] = t.[SUM_INSURED] * 1.00
          FROM dbo.FLEET_ROUTE AS t
         WHERE t.[ROUTE_NO] = @RouteNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 8
        UPDATE t
           SET t.[DEDUCTIBLE_AMOUNT] = t.[DEDUCTIBLE_AMOUNT] * 1.05
          FROM dbo.FLEET_ROUTE AS t
         WHERE t.[ROUTE_NO] = @RouteNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 9
        UPDATE t
           SET t.[QUANTITY] = t.[QUANTITY] + 1
          FROM dbo.FLEET_ROUTE AS t
         WHERE t.[ROUTE_NO] = @RouteNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 10
        UPDATE t
           SET t.[TAX_AMOUNT] = t.[TAX_AMOUNT] * 1.00
          FROM dbo.FLEET_ROUTE AS t
         WHERE t.[ROUTE_NO] = @RouteNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        INSERT INTO dbo.AUDIT_LOG (TABLE_NAME, KEY_VALUE, USER_ID, LOGGED_AT)
        VALUES (N'FLEET_ROUTE', @RouteNo, @UserId, SYSUTCDATETIME());
        COMMIT TRANSACTION;
    END TRY
    BEGIN CATCH
        IF @@TRANCOUNT > 0 ROLLBACK TRANSACTION;
        THROW;
    END CATCH
END
GO
