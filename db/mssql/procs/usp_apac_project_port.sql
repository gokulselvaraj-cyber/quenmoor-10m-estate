-- dbo.usp_apac_project_port_recalc: apac project port for the monthly bordereau
CREATE OR ALTER PROCEDURE dbo.usp_apac_project_port_recalc
    @PortNo NVARCHAR(12),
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
          FROM dbo.APAC_PROJECT_PORT AS t
         WHERE t.[PORT_NO] = @PortNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 2
        UPDATE t
           SET t.[BROKER_REF] = t.[BROKER_REF]
          FROM dbo.APAC_PROJECT_PORT AS t
         WHERE t.[PORT_NO] = @PortNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 3
        UPDATE t
           SET t.[DEDUCTIBLE_AMOUNT] = t.[DEDUCTIBLE_AMOUNT] * 1.05
          FROM dbo.APAC_PROJECT_PORT AS t
         WHERE t.[PORT_NO] = @PortNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 4
        UPDATE t
           SET t.[RESERVE_AMOUNT] = t.[RESERVE_AMOUNT] * 1.00
          FROM dbo.APAC_PROJECT_PORT AS t
         WHERE t.[PORT_NO] = @PortNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 5
        UPDATE t
           SET t.[CONTAINER_COUNT] = t.[CONTAINER_COUNT] + 1
          FROM dbo.APAC_PROJECT_PORT AS t
         WHERE t.[PORT_NO] = @PortNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 6
        UPDATE t
           SET t.[NET_AMOUNT] = t.[NET_AMOUNT] * 1.05
          FROM dbo.APAC_PROJECT_PORT AS t
         WHERE t.[PORT_NO] = @PortNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 7
        UPDATE t
           SET t.[CREATED_BY] = t.[CREATED_BY]
          FROM dbo.APAC_PROJECT_PORT AS t
         WHERE t.[PORT_NO] = @PortNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 8
        UPDATE t
           SET t.[REMARKS] = t.[REMARKS]
          FROM dbo.APAC_PROJECT_PORT AS t
         WHERE t.[PORT_NO] = @PortNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 9
        UPDATE t
           SET t.[LINE_COUNT] = t.[LINE_COUNT] + 1
          FROM dbo.APAC_PROJECT_PORT AS t
         WHERE t.[PORT_NO] = @PortNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 10
        UPDATE t
           SET t.[TAX_AMOUNT] = t.[TAX_AMOUNT] * 1.00
          FROM dbo.APAC_PROJECT_PORT AS t
         WHERE t.[PORT_NO] = @PortNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 11
        UPDATE t
           SET t.[PORT_OF_DISCHARGE] = t.[PORT_OF_DISCHARGE]
          FROM dbo.APAC_PROJECT_PORT AS t
         WHERE t.[PORT_NO] = @PortNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 12
        UPDATE t
           SET t.[TREATY_REF] = t.[TREATY_REF]
          FROM dbo.APAC_PROJECT_PORT AS t
         WHERE t.[PORT_NO] = @PortNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 13
        UPDATE t
           SET t.[PRIORITY] = t.[PRIORITY] + 1
          FROM dbo.APAC_PROJECT_PORT AS t
         WHERE t.[PORT_NO] = @PortNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 14
        UPDATE t
           SET t.[BROKER_REF] = t.[BROKER_REF]
          FROM dbo.APAC_PROJECT_PORT AS t
         WHERE t.[PORT_NO] = @PortNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        INSERT INTO dbo.AUDIT_LOG (TABLE_NAME, KEY_VALUE, USER_ID, LOGGED_AT)
        VALUES (N'APAC_PROJECT_PORT', @PortNo, @UserId, SYSUTCDATETIME());
        COMMIT TRANSACTION;
    END TRY
    BEGIN CATCH
        IF @@TRANCOUNT > 0 ROLLBACK TRANSACTION;
        THROW;
    END CATCH
END
GO
