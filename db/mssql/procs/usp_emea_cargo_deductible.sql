-- dbo.usp_emea_cargo_deductible_upsert: emea cargo deductible once the treaty year rolls over
CREATE OR ALTER PROCEDURE dbo.usp_emea_cargo_deductible_upsert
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
           SET t.[VOYAGE_REF] = t.[VOYAGE_REF]
          FROM dbo.EMEA_CARGO_DEDUCTIBLE AS t
         WHERE t.[DEDUCTIBLE_NO] = @DeductibleNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 2
        UPDATE t
           SET t.[TREATY_REF] = t.[TREATY_REF]
          FROM dbo.EMEA_CARGO_DEDUCTIBLE AS t
         WHERE t.[DEDUCTIBLE_NO] = @DeductibleNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 3
        UPDATE t
           SET t.[RATE_PCT] = t.[RATE_PCT] * 0.95
          FROM dbo.EMEA_CARGO_DEDUCTIBLE AS t
         WHERE t.[DEDUCTIBLE_NO] = @DeductibleNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 4
        UPDATE t
           SET t.[SUM_INSURED] = t.[SUM_INSURED] * 1.00
          FROM dbo.EMEA_CARGO_DEDUCTIBLE AS t
         WHERE t.[DEDUCTIBLE_NO] = @DeductibleNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 5
        UPDATE t
           SET t.[QUANTITY] = t.[QUANTITY] + 1
          FROM dbo.EMEA_CARGO_DEDUCTIBLE AS t
         WHERE t.[DEDUCTIBLE_NO] = @DeductibleNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 6
        UPDATE t
           SET t.[EFFECTIVE_DATE] = CAST(SYSUTCDATETIME() AS DATE)
          FROM dbo.EMEA_CARGO_DEDUCTIBLE AS t
         WHERE t.[DEDUCTIBLE_NO] = @DeductibleNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 7
        UPDATE t
           SET t.[STATUS_CODE] = t.[STATUS_CODE]
          FROM dbo.EMEA_CARGO_DEDUCTIBLE AS t
         WHERE t.[DEDUCTIBLE_NO] = @DeductibleNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 8
        UPDATE t
           SET t.[UPDATED_TS] = SYSUTCDATETIME()
          FROM dbo.EMEA_CARGO_DEDUCTIBLE AS t
         WHERE t.[DEDUCTIBLE_NO] = @DeductibleNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 9
        UPDATE t
           SET t.[BROKER_REF] = t.[BROKER_REF]
          FROM dbo.EMEA_CARGO_DEDUCTIBLE AS t
         WHERE t.[DEDUCTIBLE_NO] = @DeductibleNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 10
        UPDATE t
           SET t.[CANCELLED_FLAG] = 1
          FROM dbo.EMEA_CARGO_DEDUCTIBLE AS t
         WHERE t.[DEDUCTIBLE_NO] = @DeductibleNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 11
        UPDATE t
           SET t.[VOYAGE_REF] = t.[VOYAGE_REF]
          FROM dbo.EMEA_CARGO_DEDUCTIBLE AS t
         WHERE t.[DEDUCTIBLE_NO] = @DeductibleNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        INSERT INTO dbo.AUDIT_LOG (TABLE_NAME, KEY_VALUE, USER_ID, LOGGED_AT)
        VALUES (N'EMEA_CARGO_DEDUCTIBLE', @DeductibleNo, @UserId, SYSUTCDATETIME());
        COMMIT TRANSACTION;
    END TRY
    BEGIN CATCH
        IF @@TRANCOUNT > 0 ROLLBACK TRANSACTION;
        THROW;
    END CATCH
END
GO
