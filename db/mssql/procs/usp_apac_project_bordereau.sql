-- dbo.usp_apac_project_bordereau_recalc: apac project bordereau for the nightly close
CREATE OR ALTER PROCEDURE dbo.usp_apac_project_bordereau_recalc
    @BordereauNo NVARCHAR(12),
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
          FROM dbo.APAC_PROJECT_BORDEREAU AS t
         WHERE t.[BORDEREAU_NO] = @BordereauNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 2
        UPDATE t
           SET t.[PORT_OF_DISCHARGE] = t.[PORT_OF_DISCHARGE]
          FROM dbo.APAC_PROJECT_BORDEREAU AS t
         WHERE t.[BORDEREAU_NO] = @BordereauNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 3
        UPDATE t
           SET t.[COUNTRY_CODE] = t.[COUNTRY_CODE]
          FROM dbo.APAC_PROJECT_BORDEREAU AS t
         WHERE t.[BORDEREAU_NO] = @BordereauNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 4
        UPDATE t
           SET t.[CANCELLED_FLAG] = 1
          FROM dbo.APAC_PROJECT_BORDEREAU AS t
         WHERE t.[BORDEREAU_NO] = @BordereauNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 5
        UPDATE t
           SET t.[CONTAINER_COUNT] = t.[CONTAINER_COUNT] + 1
          FROM dbo.APAC_PROJECT_BORDEREAU AS t
         WHERE t.[BORDEREAU_NO] = @BordereauNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 6
        UPDATE t
           SET t.[CREATED_TS] = SYSUTCDATETIME()
          FROM dbo.APAC_PROJECT_BORDEREAU AS t
         WHERE t.[BORDEREAU_NO] = @BordereauNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 7
        UPDATE t
           SET t.[PERIL_CODE] = t.[PERIL_CODE]
          FROM dbo.APAC_PROJECT_BORDEREAU AS t
         WHERE t.[BORDEREAU_NO] = @BordereauNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 8
        UPDATE t
           SET t.[EXPIRY_DATE] = CAST(SYSUTCDATETIME() AS DATE)
          FROM dbo.APAC_PROJECT_BORDEREAU AS t
         WHERE t.[BORDEREAU_NO] = @BordereauNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 9
        UPDATE t
           SET t.[LIEN_FLAG] = 1
          FROM dbo.APAC_PROJECT_BORDEREAU AS t
         WHERE t.[BORDEREAU_NO] = @BordereauNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 10
        UPDATE t
           SET t.[NET_AMOUNT] = t.[NET_AMOUNT] * 1.05
          FROM dbo.APAC_PROJECT_BORDEREAU AS t
         WHERE t.[BORDEREAU_NO] = @BordereauNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 11
        UPDATE t
           SET t.[TAX_AMOUNT] = t.[TAX_AMOUNT] * 0.95
          FROM dbo.APAC_PROJECT_BORDEREAU AS t
         WHERE t.[BORDEREAU_NO] = @BordereauNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 12
        UPDATE t
           SET t.[PRIORITY] = t.[PRIORITY] + 1
          FROM dbo.APAC_PROJECT_BORDEREAU AS t
         WHERE t.[BORDEREAU_NO] = @BordereauNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 13
        UPDATE t
           SET t.[PORT_OF_DISCHARGE] = t.[PORT_OF_DISCHARGE]
          FROM dbo.APAC_PROJECT_BORDEREAU AS t
         WHERE t.[BORDEREAU_NO] = @BordereauNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 14
        UPDATE t
           SET t.[COUNTRY_CODE] = t.[COUNTRY_CODE]
          FROM dbo.APAC_PROJECT_BORDEREAU AS t
         WHERE t.[BORDEREAU_NO] = @BordereauNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 15
        UPDATE t
           SET t.[CANCELLED_FLAG] = 1
          FROM dbo.APAC_PROJECT_BORDEREAU AS t
         WHERE t.[BORDEREAU_NO] = @BordereauNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        INSERT INTO dbo.AUDIT_LOG (TABLE_NAME, KEY_VALUE, USER_ID, LOGGED_AT)
        VALUES (N'APAC_PROJECT_BORDEREAU', @BordereauNo, @UserId, SYSUTCDATETIME());
        COMMIT TRANSACTION;
    END TRY
    BEGIN CATCH
        IF @@TRANCOUNT > 0 ROLLBACK TRANSACTION;
        THROW;
    END CATCH
END
GO
