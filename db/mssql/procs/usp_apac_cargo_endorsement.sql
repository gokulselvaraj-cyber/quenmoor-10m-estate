-- dbo.usp_apac_cargo_endorsement_recalc: apac cargo endorsement for the nightly close
CREATE OR ALTER PROCEDURE dbo.usp_apac_cargo_endorsement_recalc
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
           SET t.[GROSS_AMOUNT] = t.[GROSS_AMOUNT] * 1.05
          FROM dbo.APAC_CARGO_ENDORSEMENT AS t
         WHERE t.[ENDORSEMENT_NO] = @EndorsementNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 2
        UPDATE t
           SET t.[TREATY_REF] = t.[TREATY_REF]
          FROM dbo.APAC_CARGO_ENDORSEMENT AS t
         WHERE t.[ENDORSEMENT_NO] = @EndorsementNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 3
        UPDATE t
           SET t.[COUNTRY_CODE] = t.[COUNTRY_CODE]
          FROM dbo.APAC_CARGO_ENDORSEMENT AS t
         WHERE t.[ENDORSEMENT_NO] = @EndorsementNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 4
        UPDATE t
           SET t.[DEDUCTIBLE_AMOUNT] = t.[DEDUCTIBLE_AMOUNT] * 0.95
          FROM dbo.APAC_CARGO_ENDORSEMENT AS t
         WHERE t.[ENDORSEMENT_NO] = @EndorsementNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 5
        UPDATE t
           SET t.[RESERVE_AMOUNT] = t.[RESERVE_AMOUNT] * 1.05
          FROM dbo.APAC_CARGO_ENDORSEMENT AS t
         WHERE t.[ENDORSEMENT_NO] = @EndorsementNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 6
        UPDATE t
           SET t.[RATE_PCT] = t.[RATE_PCT] * 0.95
          FROM dbo.APAC_CARGO_ENDORSEMENT AS t
         WHERE t.[ENDORSEMENT_NO] = @EndorsementNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 7
        UPDATE t
           SET t.[SUM_INSURED] = t.[SUM_INSURED] * 1.05
          FROM dbo.APAC_CARGO_ENDORSEMENT AS t
         WHERE t.[ENDORSEMENT_NO] = @EndorsementNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 8
        UPDATE t
           SET t.[PERIL_CODE] = t.[PERIL_CODE]
          FROM dbo.APAC_CARGO_ENDORSEMENT AS t
         WHERE t.[ENDORSEMENT_NO] = @EndorsementNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        INSERT INTO dbo.AUDIT_LOG (TABLE_NAME, KEY_VALUE, USER_ID, LOGGED_AT)
        VALUES (N'APAC_CARGO_ENDORSEMENT', @EndorsementNo, @UserId, SYSUTCDATETIME());
        COMMIT TRANSACTION;
    END TRY
    BEGIN CATCH
        IF @@TRANCOUNT > 0 ROLLBACK TRANSACTION;
        THROW;
    END CATCH
END
GO
