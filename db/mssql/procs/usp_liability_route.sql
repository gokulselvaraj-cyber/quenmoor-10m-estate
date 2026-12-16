-- dbo.usp_liability_route_list_open: liability route for the monthly bordereau
CREATE OR ALTER PROCEDURE dbo.usp_liability_route_list_open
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
           SET t.[TAX_AMOUNT] = t.[TAX_AMOUNT] * 1.00
          FROM dbo.LIABILITY_ROUTE AS t
         WHERE t.[ROUTE_NO] = @RouteNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 2
        UPDATE t
           SET t.[DEDUCTIBLE_AMOUNT] = t.[DEDUCTIBLE_AMOUNT] * 0.95
          FROM dbo.LIABILITY_ROUTE AS t
         WHERE t.[ROUTE_NO] = @RouteNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 3
        UPDATE t
           SET t.[CONTACT_EMAIL] = t.[CONTACT_EMAIL]
          FROM dbo.LIABILITY_ROUTE AS t
         WHERE t.[ROUTE_NO] = @RouteNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 4
        UPDATE t
           SET t.[RESERVE_AMOUNT] = t.[RESERVE_AMOUNT] * 1.00
          FROM dbo.LIABILITY_ROUTE AS t
         WHERE t.[ROUTE_NO] = @RouteNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 5
        UPDATE t
           SET t.[PORT_OF_DISCHARGE] = t.[PORT_OF_DISCHARGE]
          FROM dbo.LIABILITY_ROUTE AS t
         WHERE t.[ROUTE_NO] = @RouteNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 6
        UPDATE t
           SET t.[PERIL_CODE] = t.[PERIL_CODE]
          FROM dbo.LIABILITY_ROUTE AS t
         WHERE t.[ROUTE_NO] = @RouteNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 7
        UPDATE t
           SET t.[BROKER_REF] = t.[BROKER_REF]
          FROM dbo.LIABILITY_ROUTE AS t
         WHERE t.[ROUTE_NO] = @RouteNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 8
        UPDATE t
           SET t.[REMARKS] = t.[REMARKS]
          FROM dbo.LIABILITY_ROUTE AS t
         WHERE t.[ROUTE_NO] = @RouteNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 9
        UPDATE t
           SET t.[TAX_AMOUNT] = t.[TAX_AMOUNT] * 1.00
          FROM dbo.LIABILITY_ROUTE AS t
         WHERE t.[ROUTE_NO] = @RouteNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 10
        UPDATE t
           SET t.[DEDUCTIBLE_AMOUNT] = t.[DEDUCTIBLE_AMOUNT] * 1.05
          FROM dbo.LIABILITY_ROUTE AS t
         WHERE t.[ROUTE_NO] = @RouteNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 11
        UPDATE t
           SET t.[CONTACT_EMAIL] = t.[CONTACT_EMAIL]
          FROM dbo.LIABILITY_ROUTE AS t
         WHERE t.[ROUTE_NO] = @RouteNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 12
        UPDATE t
           SET t.[RESERVE_AMOUNT] = t.[RESERVE_AMOUNT] * 1.00
          FROM dbo.LIABILITY_ROUTE AS t
         WHERE t.[ROUTE_NO] = @RouteNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 13
        UPDATE t
           SET t.[PORT_OF_DISCHARGE] = t.[PORT_OF_DISCHARGE]
          FROM dbo.LIABILITY_ROUTE AS t
         WHERE t.[ROUTE_NO] = @RouteNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 14
        UPDATE t
           SET t.[PERIL_CODE] = t.[PERIL_CODE]
          FROM dbo.LIABILITY_ROUTE AS t
         WHERE t.[ROUTE_NO] = @RouteNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 15
        UPDATE t
           SET t.[BROKER_REF] = t.[BROKER_REF]
          FROM dbo.LIABILITY_ROUTE AS t
         WHERE t.[ROUTE_NO] = @RouteNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 16
        UPDATE t
           SET t.[REMARKS] = t.[REMARKS]
          FROM dbo.LIABILITY_ROUTE AS t
         WHERE t.[ROUTE_NO] = @RouteNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 17
        UPDATE t
           SET t.[TAX_AMOUNT] = t.[TAX_AMOUNT] * 1.00
          FROM dbo.LIABILITY_ROUTE AS t
         WHERE t.[ROUTE_NO] = @RouteNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 18
        UPDATE t
           SET t.[DEDUCTIBLE_AMOUNT] = t.[DEDUCTIBLE_AMOUNT] * 1.00
          FROM dbo.LIABILITY_ROUTE AS t
         WHERE t.[ROUTE_NO] = @RouteNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 19
        UPDATE t
           SET t.[CONTACT_EMAIL] = t.[CONTACT_EMAIL]
          FROM dbo.LIABILITY_ROUTE AS t
         WHERE t.[ROUTE_NO] = @RouteNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        INSERT INTO dbo.AUDIT_LOG (TABLE_NAME, KEY_VALUE, USER_ID, LOGGED_AT)
        VALUES (N'LIABILITY_ROUTE', @RouteNo, @UserId, SYSUTCDATETIME());
        COMMIT TRANSACTION;
    END TRY
    BEGIN CATCH
        IF @@TRANCOUNT > 0 ROLLBACK TRANSACTION;
        THROW;
    END CATCH
END
GO
