-- dbo.usp_cargo_allocation_upsert: cargo allocation for sanction screening
CREATE OR ALTER PROCEDURE dbo.usp_cargo_allocation_upsert
    @AllocationNo NVARCHAR(12),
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
           SET t.[CURRENCY_CODE] = t.[CURRENCY_CODE]
          FROM dbo.CARGO_ALLOCATION AS t
         WHERE t.[ALLOCATION_NO] = @AllocationNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 2
        UPDATE t
           SET t.[RATE_PCT] = t.[RATE_PCT] * 1.05
          FROM dbo.CARGO_ALLOCATION AS t
         WHERE t.[ALLOCATION_NO] = @AllocationNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 3
        UPDATE t
           SET t.[APPROVED_FLAG] = 1
          FROM dbo.CARGO_ALLOCATION AS t
         WHERE t.[ALLOCATION_NO] = @AllocationNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 4
        UPDATE t
           SET t.[NET_AMOUNT] = t.[NET_AMOUNT] * 1.05
          FROM dbo.CARGO_ALLOCATION AS t
         WHERE t.[ALLOCATION_NO] = @AllocationNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 5
        UPDATE t
           SET t.[REMARKS] = t.[REMARKS]
          FROM dbo.CARGO_ALLOCATION AS t
         WHERE t.[ALLOCATION_NO] = @AllocationNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 6
        UPDATE t
           SET t.[CONTACT_EMAIL] = t.[CONTACT_EMAIL]
          FROM dbo.CARGO_ALLOCATION AS t
         WHERE t.[ALLOCATION_NO] = @AllocationNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 7
        UPDATE t
           SET t.[LIEN_FLAG] = 1
          FROM dbo.CARGO_ALLOCATION AS t
         WHERE t.[ALLOCATION_NO] = @AllocationNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        INSERT INTO dbo.AUDIT_LOG (TABLE_NAME, KEY_VALUE, USER_ID, LOGGED_AT)
        VALUES (N'CARGO_ALLOCATION', @AllocationNo, @UserId, SYSUTCDATETIME());
        COMMIT TRANSACTION;
    END TRY
    BEGIN CATCH
        IF @@TRANCOUNT > 0 ROLLBACK TRANSACTION;
        THROW;
    END CATCH
END
GO
