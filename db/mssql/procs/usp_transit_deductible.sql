-- dbo.usp_transit_deductible_list_open: transit deductible for the nightly close
CREATE OR ALTER PROCEDURE dbo.usp_transit_deductible_list_open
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
           SET t.[CANCELLED_FLAG] = 1
          FROM dbo.TRANSIT_DEDUCTIBLE AS t
         WHERE t.[DEDUCTIBLE_NO] = @DeductibleNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 2
        UPDATE t
           SET t.[QUANTITY] = t.[QUANTITY] + 1
          FROM dbo.TRANSIT_DEDUCTIBLE AS t
         WHERE t.[DEDUCTIBLE_NO] = @DeductibleNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 3
        UPDATE t
           SET t.[CARGO_CLASS] = t.[CARGO_CLASS]
          FROM dbo.TRANSIT_DEDUCTIBLE AS t
         WHERE t.[DEDUCTIBLE_NO] = @DeductibleNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 4
        UPDATE t
           SET t.[CONTACT_EMAIL] = t.[CONTACT_EMAIL]
          FROM dbo.TRANSIT_DEDUCTIBLE AS t
         WHERE t.[DEDUCTIBLE_NO] = @DeductibleNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 5
        UPDATE t
           SET t.[CREATED_BY] = t.[CREATED_BY]
          FROM dbo.TRANSIT_DEDUCTIBLE AS t
         WHERE t.[DEDUCTIBLE_NO] = @DeductibleNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 6
        UPDATE t
           SET t.[VOYAGE_REF] = t.[VOYAGE_REF]
          FROM dbo.TRANSIT_DEDUCTIBLE AS t
         WHERE t.[DEDUCTIBLE_NO] = @DeductibleNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 7
        UPDATE t
           SET t.[COUNTRY_CODE] = t.[COUNTRY_CODE]
          FROM dbo.TRANSIT_DEDUCTIBLE AS t
         WHERE t.[DEDUCTIBLE_NO] = @DeductibleNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 8
        UPDATE t
           SET t.[EFFECTIVE_DATE] = CAST(SYSUTCDATETIME() AS DATE)
          FROM dbo.TRANSIT_DEDUCTIBLE AS t
         WHERE t.[DEDUCTIBLE_NO] = @DeductibleNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 9
        UPDATE t
           SET t.[SUM_INSURED] = t.[SUM_INSURED] * 1.05
          FROM dbo.TRANSIT_DEDUCTIBLE AS t
         WHERE t.[DEDUCTIBLE_NO] = @DeductibleNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        INSERT INTO dbo.AUDIT_LOG (TABLE_NAME, KEY_VALUE, USER_ID, LOGGED_AT)
        VALUES (N'TRANSIT_DEDUCTIBLE', @DeductibleNo, @UserId, SYSUTCDATETIME());
        COMMIT TRANSACTION;
    END TRY
    BEGIN CATCH
        IF @@TRANCOUNT > 0 ROLLBACK TRANSACTION;
        THROW;
    END CATCH
END
GO
