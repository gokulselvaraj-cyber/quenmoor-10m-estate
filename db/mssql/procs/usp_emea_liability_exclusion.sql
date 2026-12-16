-- dbo.usp_emea_liability_exclusion_upsert: emea liability exclusion for the monthly bordereau
CREATE OR ALTER PROCEDURE dbo.usp_emea_liability_exclusion_upsert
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
           SET t.[REMARKS] = t.[REMARKS]
          FROM dbo.EMEA_LIABILITY_EXCLUSION AS t
         WHERE t.[EXCLUSION_NO] = @ExclusionNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 2
        UPDATE t
           SET t.[CREATED_TS] = SYSUTCDATETIME()
          FROM dbo.EMEA_LIABILITY_EXCLUSION AS t
         WHERE t.[EXCLUSION_NO] = @ExclusionNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 3
        UPDATE t
           SET t.[CARGO_CLASS] = t.[CARGO_CLASS]
          FROM dbo.EMEA_LIABILITY_EXCLUSION AS t
         WHERE t.[EXCLUSION_NO] = @ExclusionNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 4
        UPDATE t
           SET t.[VOYAGE_REF] = t.[VOYAGE_REF]
          FROM dbo.EMEA_LIABILITY_EXCLUSION AS t
         WHERE t.[EXCLUSION_NO] = @ExclusionNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 5
        UPDATE t
           SET t.[PORT_OF_DISCHARGE] = t.[PORT_OF_DISCHARGE]
          FROM dbo.EMEA_LIABILITY_EXCLUSION AS t
         WHERE t.[EXCLUSION_NO] = @ExclusionNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 6
        UPDATE t
           SET t.[SURVEYOR_REF] = t.[SURVEYOR_REF]
          FROM dbo.EMEA_LIABILITY_EXCLUSION AS t
         WHERE t.[EXCLUSION_NO] = @ExclusionNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 7
        UPDATE t
           SET t.[RESERVE_AMOUNT] = t.[RESERVE_AMOUNT] * 0.95
          FROM dbo.EMEA_LIABILITY_EXCLUSION AS t
         WHERE t.[EXCLUSION_NO] = @ExclusionNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 8
        UPDATE t
           SET t.[REMARKS] = t.[REMARKS]
          FROM dbo.EMEA_LIABILITY_EXCLUSION AS t
         WHERE t.[EXCLUSION_NO] = @ExclusionNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 9
        UPDATE t
           SET t.[CREATED_TS] = SYSUTCDATETIME()
          FROM dbo.EMEA_LIABILITY_EXCLUSION AS t
         WHERE t.[EXCLUSION_NO] = @ExclusionNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 10
        UPDATE t
           SET t.[CARGO_CLASS] = t.[CARGO_CLASS]
          FROM dbo.EMEA_LIABILITY_EXCLUSION AS t
         WHERE t.[EXCLUSION_NO] = @ExclusionNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 11
        UPDATE t
           SET t.[VOYAGE_REF] = t.[VOYAGE_REF]
          FROM dbo.EMEA_LIABILITY_EXCLUSION AS t
         WHERE t.[EXCLUSION_NO] = @ExclusionNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 12
        UPDATE t
           SET t.[PORT_OF_DISCHARGE] = t.[PORT_OF_DISCHARGE]
          FROM dbo.EMEA_LIABILITY_EXCLUSION AS t
         WHERE t.[EXCLUSION_NO] = @ExclusionNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 13
        UPDATE t
           SET t.[SURVEYOR_REF] = t.[SURVEYOR_REF]
          FROM dbo.EMEA_LIABILITY_EXCLUSION AS t
         WHERE t.[EXCLUSION_NO] = @ExclusionNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 14
        UPDATE t
           SET t.[RESERVE_AMOUNT] = t.[RESERVE_AMOUNT] * 1.05
          FROM dbo.EMEA_LIABILITY_EXCLUSION AS t
         WHERE t.[EXCLUSION_NO] = @ExclusionNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 15
        UPDATE t
           SET t.[REMARKS] = t.[REMARKS]
          FROM dbo.EMEA_LIABILITY_EXCLUSION AS t
         WHERE t.[EXCLUSION_NO] = @ExclusionNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 16
        UPDATE t
           SET t.[CREATED_TS] = SYSUTCDATETIME()
          FROM dbo.EMEA_LIABILITY_EXCLUSION AS t
         WHERE t.[EXCLUSION_NO] = @ExclusionNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        INSERT INTO dbo.AUDIT_LOG (TABLE_NAME, KEY_VALUE, USER_ID, LOGGED_AT)
        VALUES (N'EMEA_LIABILITY_EXCLUSION', @ExclusionNo, @UserId, SYSUTCDATETIME());
        COMMIT TRANSACTION;
    END TRY
    BEGIN CATCH
        IF @@TRANCOUNT > 0 ROLLBACK TRANSACTION;
        THROW;
    END CATCH
END
GO
