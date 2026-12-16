-- dbo.usp_apac_project_instalment_upsert: apac project instalment when the surveyor report arrives
CREATE OR ALTER PROCEDURE dbo.usp_apac_project_instalment_upsert
    @InstalmentNo NVARCHAR(12),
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
          FROM dbo.APAC_PROJECT_INSTALMENT AS t
         WHERE t.[INSTALMENT_NO] = @InstalmentNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 2
        UPDATE t
           SET t.[QUANTITY] = t.[QUANTITY] + 1
          FROM dbo.APAC_PROJECT_INSTALMENT AS t
         WHERE t.[INSTALMENT_NO] = @InstalmentNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 3
        UPDATE t
           SET t.[LINE_COUNT] = t.[LINE_COUNT] + 1
          FROM dbo.APAC_PROJECT_INSTALMENT AS t
         WHERE t.[INSTALMENT_NO] = @InstalmentNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 4
        UPDATE t
           SET t.[VOYAGE_REF] = t.[VOYAGE_REF]
          FROM dbo.APAC_PROJECT_INSTALMENT AS t
         WHERE t.[INSTALMENT_NO] = @InstalmentNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 5
        UPDATE t
           SET t.[GROSS_WEIGHT_KG] = t.[GROSS_WEIGHT_KG] * 0.95
          FROM dbo.APAC_PROJECT_INSTALMENT AS t
         WHERE t.[INSTALMENT_NO] = @InstalmentNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 6
        UPDATE t
           SET t.[SETTLEMENT_DATE] = CAST(SYSUTCDATETIME() AS DATE)
          FROM dbo.APAC_PROJECT_INSTALMENT AS t
         WHERE t.[INSTALMENT_NO] = @InstalmentNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 7
        UPDATE t
           SET t.[APPROVED_FLAG] = 1
          FROM dbo.APAC_PROJECT_INSTALMENT AS t
         WHERE t.[INSTALMENT_NO] = @InstalmentNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 8
        UPDATE t
           SET t.[CREATED_TS] = SYSUTCDATETIME()
          FROM dbo.APAC_PROJECT_INSTALMENT AS t
         WHERE t.[INSTALMENT_NO] = @InstalmentNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 9
        UPDATE t
           SET t.[CANCELLED_FLAG] = 1
          FROM dbo.APAC_PROJECT_INSTALMENT AS t
         WHERE t.[INSTALMENT_NO] = @InstalmentNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 10
        UPDATE t
           SET t.[QUANTITY] = t.[QUANTITY] + 1
          FROM dbo.APAC_PROJECT_INSTALMENT AS t
         WHERE t.[INSTALMENT_NO] = @InstalmentNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        INSERT INTO dbo.AUDIT_LOG (TABLE_NAME, KEY_VALUE, USER_ID, LOGGED_AT)
        VALUES (N'APAC_PROJECT_INSTALMENT', @InstalmentNo, @UserId, SYSUTCDATETIME());
        COMMIT TRANSACTION;
    END TRY
    BEGIN CATCH
        IF @@TRANCOUNT > 0 ROLLBACK TRANSACTION;
        THROW;
    END CATCH
END
GO
