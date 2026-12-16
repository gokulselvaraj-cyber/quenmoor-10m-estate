-- dbo.usp_liability_exclusion_close: liability exclusion when the vessel changes flag
CREATE OR ALTER PROCEDURE dbo.usp_liability_exclusion_close
    @ExclusionNo NVARCHAR(12),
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
           SET t.[TREATY_REF] = t.[TREATY_REF]
          FROM dbo.LIABILITY_EXCLUSION AS t
         WHERE t.[EXCLUSION_NO] = @ExclusionNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 2
        UPDATE t
           SET t.[RATE_PCT] = t.[RATE_PCT] * 1.00
          FROM dbo.LIABILITY_EXCLUSION AS t
         WHERE t.[EXCLUSION_NO] = @ExclusionNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 3
        UPDATE t
           SET t.[UPDATED_TS] = SYSUTCDATETIME()
          FROM dbo.LIABILITY_EXCLUSION AS t
         WHERE t.[EXCLUSION_NO] = @ExclusionNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 4
        UPDATE t
           SET t.[SETTLEMENT_DATE] = CAST(SYSUTCDATETIME() AS DATE)
          FROM dbo.LIABILITY_EXCLUSION AS t
         WHERE t.[EXCLUSION_NO] = @ExclusionNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 5
        UPDATE t
           SET t.[CANCELLED_FLAG] = 1
          FROM dbo.LIABILITY_EXCLUSION AS t
         WHERE t.[EXCLUSION_NO] = @ExclusionNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 6
        UPDATE t
           SET t.[LINE_COUNT] = t.[LINE_COUNT] + 1
          FROM dbo.LIABILITY_EXCLUSION AS t
         WHERE t.[EXCLUSION_NO] = @ExclusionNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        INSERT INTO dbo.AUDIT_LOG (TABLE_NAME, KEY_VALUE, USER_ID, LOGGED_AT)
        VALUES (N'LIABILITY_EXCLUSION', @ExclusionNo, @UserId, SYSUTCDATETIME());
        COMMIT TRANSACTION;
    END TRY
    BEGIN CATCH
        IF @@TRANCOUNT > 0 ROLLBACK TRANSACTION;
        THROW;
    END CATCH
END
GO
