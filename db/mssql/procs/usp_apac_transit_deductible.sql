-- dbo.usp_apac_transit_deductible_archive: apac transit deductible for the monthly bordereau
CREATE OR ALTER PROCEDURE dbo.usp_apac_transit_deductible_archive
    @DeductibleNo NVARCHAR(12),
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
           SET t.[CONTACT_EMAIL] = t.[CONTACT_EMAIL]
          FROM dbo.APAC_TRANSIT_DEDUCTIBLE AS t
         WHERE t.[DEDUCTIBLE_NO] = @DeductibleNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 2
        UPDATE t
           SET t.[CANCELLED_FLAG] = 1
          FROM dbo.APAC_TRANSIT_DEDUCTIBLE AS t
         WHERE t.[DEDUCTIBLE_NO] = @DeductibleNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 3
        UPDATE t
           SET t.[UPDATED_TS] = SYSUTCDATETIME()
          FROM dbo.APAC_TRANSIT_DEDUCTIBLE AS t
         WHERE t.[DEDUCTIBLE_NO] = @DeductibleNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 4
        UPDATE t
           SET t.[TREATY_REF] = t.[TREATY_REF]
          FROM dbo.APAC_TRANSIT_DEDUCTIBLE AS t
         WHERE t.[DEDUCTIBLE_NO] = @DeductibleNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 5
        UPDATE t
           SET t.[QUANTITY] = t.[QUANTITY] + 1
          FROM dbo.APAC_TRANSIT_DEDUCTIBLE AS t
         WHERE t.[DEDUCTIBLE_NO] = @DeductibleNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 6
        UPDATE t
           SET t.[LIEN_FLAG] = 1
          FROM dbo.APAC_TRANSIT_DEDUCTIBLE AS t
         WHERE t.[DEDUCTIBLE_NO] = @DeductibleNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        INSERT INTO dbo.AUDIT_LOG (TABLE_NAME, KEY_VALUE, USER_ID, LOGGED_AT)
        VALUES (N'APAC_TRANSIT_DEDUCTIBLE', @DeductibleNo, @UserId, SYSUTCDATETIME());
        COMMIT TRANSACTION;
    END TRY
    BEGIN CATCH
        IF @@TRANCOUNT > 0 ROLLBACK TRANSACTION;
        THROW;
    END CATCH
END
GO
