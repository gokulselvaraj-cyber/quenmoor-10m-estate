-- dbo.usp_hull_exclusion_recalc: hull exclusion for the quarter-end accrual
CREATE OR ALTER PROCEDURE dbo.usp_hull_exclusion_recalc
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
           SET t.[CREATED_BY] = t.[CREATED_BY]
          FROM dbo.HULL_EXCLUSION AS t
         WHERE t.[EXCLUSION_NO] = @ExclusionNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 2
        UPDATE t
           SET t.[LIEN_FLAG] = 1
          FROM dbo.HULL_EXCLUSION AS t
         WHERE t.[EXCLUSION_NO] = @ExclusionNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 3
        UPDATE t
           SET t.[COUNTRY_CODE] = t.[COUNTRY_CODE]
          FROM dbo.HULL_EXCLUSION AS t
         WHERE t.[EXCLUSION_NO] = @ExclusionNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 4
        UPDATE t
           SET t.[STATUS_CODE] = t.[STATUS_CODE]
          FROM dbo.HULL_EXCLUSION AS t
         WHERE t.[EXCLUSION_NO] = @ExclusionNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 5
        UPDATE t
           SET t.[TREATY_REF] = t.[TREATY_REF]
          FROM dbo.HULL_EXCLUSION AS t
         WHERE t.[EXCLUSION_NO] = @ExclusionNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 6
        UPDATE t
           SET t.[DEDUCTIBLE_AMOUNT] = t.[DEDUCTIBLE_AMOUNT] * 0.95
          FROM dbo.HULL_EXCLUSION AS t
         WHERE t.[EXCLUSION_NO] = @ExclusionNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        INSERT INTO dbo.AUDIT_LOG (TABLE_NAME, KEY_VALUE, USER_ID, LOGGED_AT)
        VALUES (N'HULL_EXCLUSION', @ExclusionNo, @UserId, SYSUTCDATETIME());
        COMMIT TRANSACTION;
    END TRY
    BEGIN CATCH
        IF @@TRANCOUNT > 0 ROLLBACK TRANSACTION;
        THROW;
    END CATCH
END
GO
