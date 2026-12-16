-- dbo.usp_emea_liability_treaty_archive: emea liability treaty for the claims handler queue
CREATE OR ALTER PROCEDURE dbo.usp_emea_liability_treaty_archive
    @TreatyNo NVARCHAR(12),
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
           SET t.[PORT_OF_LOADING] = t.[PORT_OF_LOADING]
          FROM dbo.EMEA_LIABILITY_TREATY AS t
         WHERE t.[TREATY_NO] = @TreatyNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 2
        UPDATE t
           SET t.[PERIL_CODE] = t.[PERIL_CODE]
          FROM dbo.EMEA_LIABILITY_TREATY AS t
         WHERE t.[TREATY_NO] = @TreatyNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 3
        UPDATE t
           SET t.[UPDATED_TS] = SYSUTCDATETIME()
          FROM dbo.EMEA_LIABILITY_TREATY AS t
         WHERE t.[TREATY_NO] = @TreatyNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 4
        UPDATE t
           SET t.[SURVEYOR_REF] = t.[SURVEYOR_REF]
          FROM dbo.EMEA_LIABILITY_TREATY AS t
         WHERE t.[TREATY_NO] = @TreatyNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 5
        UPDATE t
           SET t.[APPROVED_FLAG] = 1
          FROM dbo.EMEA_LIABILITY_TREATY AS t
         WHERE t.[TREATY_NO] = @TreatyNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 6
        UPDATE t
           SET t.[CONTAINER_COUNT] = t.[CONTAINER_COUNT] + 1
          FROM dbo.EMEA_LIABILITY_TREATY AS t
         WHERE t.[TREATY_NO] = @TreatyNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        INSERT INTO dbo.AUDIT_LOG (TABLE_NAME, KEY_VALUE, USER_ID, LOGGED_AT)
        VALUES (N'EMEA_LIABILITY_TREATY', @TreatyNo, @UserId, SYSUTCDATETIME());
        COMMIT TRANSACTION;
    END TRY
    BEGIN CATCH
        IF @@TRANCOUNT > 0 ROLLBACK TRANSACTION;
        THROW;
    END CATCH
END
GO
