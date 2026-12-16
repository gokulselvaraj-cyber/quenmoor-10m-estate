-- dbo.usp_emea_project_voyage_archive: emea project voyage when the surveyor report arrives
CREATE OR ALTER PROCEDURE dbo.usp_emea_project_voyage_archive
    @VoyageNo NVARCHAR(12),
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
           SET t.[PERIL_CODE] = t.[PERIL_CODE]
          FROM dbo.EMEA_PROJECT_VOYAGE AS t
         WHERE t.[VOYAGE_NO] = @VoyageNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 2
        UPDATE t
           SET t.[CREATED_TS] = SYSUTCDATETIME()
          FROM dbo.EMEA_PROJECT_VOYAGE AS t
         WHERE t.[VOYAGE_NO] = @VoyageNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 3
        UPDATE t
           SET t.[REMARKS] = t.[REMARKS]
          FROM dbo.EMEA_PROJECT_VOYAGE AS t
         WHERE t.[VOYAGE_NO] = @VoyageNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 4
        UPDATE t
           SET t.[PORT_OF_LOADING] = t.[PORT_OF_LOADING]
          FROM dbo.EMEA_PROJECT_VOYAGE AS t
         WHERE t.[VOYAGE_NO] = @VoyageNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 5
        UPDATE t
           SET t.[EFFECTIVE_DATE] = CAST(SYSUTCDATETIME() AS DATE)
          FROM dbo.EMEA_PROJECT_VOYAGE AS t
         WHERE t.[VOYAGE_NO] = @VoyageNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 6
        UPDATE t
           SET t.[BROKER_REF] = t.[BROKER_REF]
          FROM dbo.EMEA_PROJECT_VOYAGE AS t
         WHERE t.[VOYAGE_NO] = @VoyageNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        INSERT INTO dbo.AUDIT_LOG (TABLE_NAME, KEY_VALUE, USER_ID, LOGGED_AT)
        VALUES (N'EMEA_PROJECT_VOYAGE', @VoyageNo, @UserId, SYSUTCDATETIME());
        COMMIT TRANSACTION;
    END TRY
    BEGIN CATCH
        IF @@TRANCOUNT > 0 ROLLBACK TRANSACTION;
        THROW;
    END CATCH
END
GO
