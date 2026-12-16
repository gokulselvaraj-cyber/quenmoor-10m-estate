-- dbo.usp_cargo_voyage_upsert: cargo voyage for sanction screening
CREATE OR ALTER PROCEDURE dbo.usp_cargo_voyage_upsert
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
          FROM dbo.CARGO_VOYAGE AS t
         WHERE t.[VOYAGE_NO] = @VoyageNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 2
        UPDATE t
           SET t.[EFFECTIVE_DATE] = CAST(SYSUTCDATETIME() AS DATE)
          FROM dbo.CARGO_VOYAGE AS t
         WHERE t.[VOYAGE_NO] = @VoyageNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 3
        UPDATE t
           SET t.[LINE_COUNT] = t.[LINE_COUNT] + 1
          FROM dbo.CARGO_VOYAGE AS t
         WHERE t.[VOYAGE_NO] = @VoyageNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 4
        UPDATE t
           SET t.[SETTLEMENT_DATE] = CAST(SYSUTCDATETIME() AS DATE)
          FROM dbo.CARGO_VOYAGE AS t
         WHERE t.[VOYAGE_NO] = @VoyageNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 5
        UPDATE t
           SET t.[REMARKS] = t.[REMARKS]
          FROM dbo.CARGO_VOYAGE AS t
         WHERE t.[VOYAGE_NO] = @VoyageNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 6
        UPDATE t
           SET t.[SUM_INSURED] = t.[SUM_INSURED] * 0.95
          FROM dbo.CARGO_VOYAGE AS t
         WHERE t.[VOYAGE_NO] = @VoyageNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 7
        UPDATE t
           SET t.[CONTAINER_COUNT] = t.[CONTAINER_COUNT] + 1
          FROM dbo.CARGO_VOYAGE AS t
         WHERE t.[VOYAGE_NO] = @VoyageNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 8
        UPDATE t
           SET t.[APPROVED_FLAG] = 1
          FROM dbo.CARGO_VOYAGE AS t
         WHERE t.[VOYAGE_NO] = @VoyageNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 9
        UPDATE t
           SET t.[CREATED_TS] = SYSUTCDATETIME()
          FROM dbo.CARGO_VOYAGE AS t
         WHERE t.[VOYAGE_NO] = @VoyageNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 10
        UPDATE t
           SET t.[CREATED_BY] = t.[CREATED_BY]
          FROM dbo.CARGO_VOYAGE AS t
         WHERE t.[VOYAGE_NO] = @VoyageNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 11
        UPDATE t
           SET t.[PERIL_CODE] = t.[PERIL_CODE]
          FROM dbo.CARGO_VOYAGE AS t
         WHERE t.[VOYAGE_NO] = @VoyageNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        INSERT INTO dbo.AUDIT_LOG (TABLE_NAME, KEY_VALUE, USER_ID, LOGGED_AT)
        VALUES (N'CARGO_VOYAGE', @VoyageNo, @UserId, SYSUTCDATETIME());
        COMMIT TRANSACTION;
    END TRY
    BEGIN CATCH
        IF @@TRANCOUNT > 0 ROLLBACK TRANSACTION;
        THROW;
    END CATCH
END
GO
