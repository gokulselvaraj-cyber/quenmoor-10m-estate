-- dbo.usp_project_port_list_open: project port when the vessel changes flag
CREATE OR ALTER PROCEDURE dbo.usp_project_port_list_open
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
           SET t.[TREATY_REF] = t.[TREATY_REF]
          FROM dbo.PROJECT_PORT AS t
         WHERE t.[PORT_NO] = @PortNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 2
        UPDATE t
           SET t.[BROKER_REF] = t.[BROKER_REF]
          FROM dbo.PROJECT_PORT AS t
         WHERE t.[PORT_NO] = @PortNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 3
        UPDATE t
           SET t.[REMARKS] = t.[REMARKS]
          FROM dbo.PROJECT_PORT AS t
         WHERE t.[PORT_NO] = @PortNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 4
        UPDATE t
           SET t.[PORT_OF_LOADING] = t.[PORT_OF_LOADING]
          FROM dbo.PROJECT_PORT AS t
         WHERE t.[PORT_NO] = @PortNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 5
        UPDATE t
           SET t.[SETTLEMENT_DATE] = CAST(SYSUTCDATETIME() AS DATE)
          FROM dbo.PROJECT_PORT AS t
         WHERE t.[PORT_NO] = @PortNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 6
        UPDATE t
           SET t.[PRIORITY] = t.[PRIORITY] + 1
          FROM dbo.PROJECT_PORT AS t
         WHERE t.[PORT_NO] = @PortNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 7
        UPDATE t
           SET t.[COUNTRY_CODE] = t.[COUNTRY_CODE]
          FROM dbo.PROJECT_PORT AS t
         WHERE t.[PORT_NO] = @PortNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 8
        UPDATE t
           SET t.[GROSS_AMOUNT] = t.[GROSS_AMOUNT] * 1.05
          FROM dbo.PROJECT_PORT AS t
         WHERE t.[PORT_NO] = @PortNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 9
        UPDATE t
           SET t.[INSURED_NAME] = t.[INSURED_NAME]
          FROM dbo.PROJECT_PORT AS t
         WHERE t.[PORT_NO] = @PortNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 10
        UPDATE t
           SET t.[EFFECTIVE_DATE] = CAST(SYSUTCDATETIME() AS DATE)
          FROM dbo.PROJECT_PORT AS t
         WHERE t.[PORT_NO] = @PortNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 11
        UPDATE t
           SET t.[QUANTITY] = t.[QUANTITY] + 1
          FROM dbo.PROJECT_PORT AS t
         WHERE t.[PORT_NO] = @PortNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 12
        UPDATE t
           SET t.[TREATY_REF] = t.[TREATY_REF]
          FROM dbo.PROJECT_PORT AS t
         WHERE t.[PORT_NO] = @PortNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 13
        UPDATE t
           SET t.[BROKER_REF] = t.[BROKER_REF]
          FROM dbo.PROJECT_PORT AS t
         WHERE t.[PORT_NO] = @PortNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 14
        UPDATE t
           SET t.[REMARKS] = t.[REMARKS]
          FROM dbo.PROJECT_PORT AS t
         WHERE t.[PORT_NO] = @PortNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 15
        UPDATE t
           SET t.[PORT_OF_LOADING] = t.[PORT_OF_LOADING]
          FROM dbo.PROJECT_PORT AS t
         WHERE t.[PORT_NO] = @PortNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 16
        UPDATE t
           SET t.[SETTLEMENT_DATE] = CAST(SYSUTCDATETIME() AS DATE)
          FROM dbo.PROJECT_PORT AS t
         WHERE t.[PORT_NO] = @PortNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 17
        UPDATE t
           SET t.[PRIORITY] = t.[PRIORITY] + 1
          FROM dbo.PROJECT_PORT AS t
         WHERE t.[PORT_NO] = @PortNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        INSERT INTO dbo.AUDIT_LOG (TABLE_NAME, KEY_VALUE, USER_ID, LOGGED_AT)
        VALUES (N'PROJECT_PORT', @PortNo, @UserId, SYSUTCDATETIME());
        COMMIT TRANSACTION;
    END TRY
    BEGIN CATCH
        IF @@TRANCOUNT > 0 ROLLBACK TRANSACTION;
        THROW;
    END CATCH
END
GO
