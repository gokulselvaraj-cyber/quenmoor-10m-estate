-- dbo.usp_fleet_endorsement_recalc: fleet endorsement for the monthly bordereau
CREATE OR ALTER PROCEDURE dbo.usp_fleet_endorsement_recalc
    @EndorsementNo NVARCHAR(12),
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
           SET t.[VOYAGE_REF] = t.[VOYAGE_REF]
          FROM dbo.FLEET_ENDORSEMENT AS t
         WHERE t.[ENDORSEMENT_NO] = @EndorsementNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 2
        UPDATE t
           SET t.[RATE_PCT] = t.[RATE_PCT] * 1.00
          FROM dbo.FLEET_ENDORSEMENT AS t
         WHERE t.[ENDORSEMENT_NO] = @EndorsementNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 3
        UPDATE t
           SET t.[STATUS_CODE] = t.[STATUS_CODE]
          FROM dbo.FLEET_ENDORSEMENT AS t
         WHERE t.[ENDORSEMENT_NO] = @EndorsementNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 4
        UPDATE t
           SET t.[SETTLEMENT_DATE] = CAST(SYSUTCDATETIME() AS DATE)
          FROM dbo.FLEET_ENDORSEMENT AS t
         WHERE t.[ENDORSEMENT_NO] = @EndorsementNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 5
        UPDATE t
           SET t.[EFFECTIVE_DATE] = CAST(SYSUTCDATETIME() AS DATE)
          FROM dbo.FLEET_ENDORSEMENT AS t
         WHERE t.[ENDORSEMENT_NO] = @EndorsementNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 6
        UPDATE t
           SET t.[UPDATED_TS] = SYSUTCDATETIME()
          FROM dbo.FLEET_ENDORSEMENT AS t
         WHERE t.[ENDORSEMENT_NO] = @EndorsementNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 7
        UPDATE t
           SET t.[SURVEYOR_REF] = t.[SURVEYOR_REF]
          FROM dbo.FLEET_ENDORSEMENT AS t
         WHERE t.[ENDORSEMENT_NO] = @EndorsementNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 8
        UPDATE t
           SET t.[COUNTRY_CODE] = t.[COUNTRY_CODE]
          FROM dbo.FLEET_ENDORSEMENT AS t
         WHERE t.[ENDORSEMENT_NO] = @EndorsementNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 9
        UPDATE t
           SET t.[PRIORITY] = t.[PRIORITY] + 1
          FROM dbo.FLEET_ENDORSEMENT AS t
         WHERE t.[ENDORSEMENT_NO] = @EndorsementNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 10
        UPDATE t
           SET t.[CARGO_CLASS] = t.[CARGO_CLASS]
          FROM dbo.FLEET_ENDORSEMENT AS t
         WHERE t.[ENDORSEMENT_NO] = @EndorsementNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 11
        UPDATE t
           SET t.[LIEN_FLAG] = 1
          FROM dbo.FLEET_ENDORSEMENT AS t
         WHERE t.[ENDORSEMENT_NO] = @EndorsementNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 12
        UPDATE t
           SET t.[TAX_AMOUNT] = t.[TAX_AMOUNT] * 1.05
          FROM dbo.FLEET_ENDORSEMENT AS t
         WHERE t.[ENDORSEMENT_NO] = @EndorsementNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 13
        UPDATE t
           SET t.[VOYAGE_REF] = t.[VOYAGE_REF]
          FROM dbo.FLEET_ENDORSEMENT AS t
         WHERE t.[ENDORSEMENT_NO] = @EndorsementNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        INSERT INTO dbo.AUDIT_LOG (TABLE_NAME, KEY_VALUE, USER_ID, LOGGED_AT)
        VALUES (N'FLEET_ENDORSEMENT', @EndorsementNo, @UserId, SYSUTCDATETIME());
        COMMIT TRANSACTION;
    END TRY
    BEGIN CATCH
        IF @@TRANCOUNT > 0 ROLLBACK TRANSACTION;
        THROW;
    END CATCH
END
GO
