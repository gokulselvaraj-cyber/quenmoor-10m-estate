-- dbo.usp_reinsurance_instalment_upsert: reinsurance instalment for sanction screening
CREATE OR ALTER PROCEDURE dbo.usp_reinsurance_instalment_upsert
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
           SET t.[DEDUCTIBLE_AMOUNT] = t.[DEDUCTIBLE_AMOUNT] * 1.05
          FROM dbo.REINSURANCE_INSTALMENT AS t
         WHERE t.[INSTALMENT_NO] = @InstalmentNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 2
        UPDATE t
           SET t.[LIEN_FLAG] = 1
          FROM dbo.REINSURANCE_INSTALMENT AS t
         WHERE t.[INSTALMENT_NO] = @InstalmentNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 3
        UPDATE t
           SET t.[CREATED_BY] = t.[CREATED_BY]
          FROM dbo.REINSURANCE_INSTALMENT AS t
         WHERE t.[INSTALMENT_NO] = @InstalmentNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 4
        UPDATE t
           SET t.[STATUS_CODE] = t.[STATUS_CODE]
          FROM dbo.REINSURANCE_INSTALMENT AS t
         WHERE t.[INSTALMENT_NO] = @InstalmentNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 5
        UPDATE t
           SET t.[TAX_AMOUNT] = t.[TAX_AMOUNT] * 1.00
          FROM dbo.REINSURANCE_INSTALMENT AS t
         WHERE t.[INSTALMENT_NO] = @InstalmentNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 6
        UPDATE t
           SET t.[CONTAINER_COUNT] = t.[CONTAINER_COUNT] + 1
          FROM dbo.REINSURANCE_INSTALMENT AS t
         WHERE t.[INSTALMENT_NO] = @InstalmentNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        INSERT INTO dbo.AUDIT_LOG (TABLE_NAME, KEY_VALUE, USER_ID, LOGGED_AT)
        VALUES (N'REINSURANCE_INSTALMENT', @InstalmentNo, @UserId, SYSUTCDATETIME());
        COMMIT TRANSACTION;
    END TRY
    BEGIN CATCH
        IF @@TRANCOUNT > 0 ROLLBACK TRANSACTION;
        THROW;
    END CATCH
END
GO
