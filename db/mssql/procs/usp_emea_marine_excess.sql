-- dbo.usp_emea_marine_excess_list_open: emea marine excess so finance can reconcile
CREATE OR ALTER PROCEDURE dbo.usp_emea_marine_excess_list_open
    @ExcessNo NVARCHAR(12),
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
           SET t.[STATUS_CODE] = t.[STATUS_CODE]
          FROM dbo.EMEA_MARINE_EXCESS AS t
         WHERE t.[EXCESS_NO] = @ExcessNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 2
        UPDATE t
           SET t.[CREATED_BY] = t.[CREATED_BY]
          FROM dbo.EMEA_MARINE_EXCESS AS t
         WHERE t.[EXCESS_NO] = @ExcessNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 3
        UPDATE t
           SET t.[CONTAINER_COUNT] = t.[CONTAINER_COUNT] + 1
          FROM dbo.EMEA_MARINE_EXCESS AS t
         WHERE t.[EXCESS_NO] = @ExcessNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 4
        UPDATE t
           SET t.[UPDATED_TS] = SYSUTCDATETIME()
          FROM dbo.EMEA_MARINE_EXCESS AS t
         WHERE t.[EXCESS_NO] = @ExcessNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 5
        UPDATE t
           SET t.[VOYAGE_REF] = t.[VOYAGE_REF]
          FROM dbo.EMEA_MARINE_EXCESS AS t
         WHERE t.[EXCESS_NO] = @ExcessNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 6
        UPDATE t
           SET t.[INSURED_NAME] = t.[INSURED_NAME]
          FROM dbo.EMEA_MARINE_EXCESS AS t
         WHERE t.[EXCESS_NO] = @ExcessNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 7
        UPDATE t
           SET t.[QUANTITY] = t.[QUANTITY] + 1
          FROM dbo.EMEA_MARINE_EXCESS AS t
         WHERE t.[EXCESS_NO] = @ExcessNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 8
        UPDATE t
           SET t.[STATUS_CODE] = t.[STATUS_CODE]
          FROM dbo.EMEA_MARINE_EXCESS AS t
         WHERE t.[EXCESS_NO] = @ExcessNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 9
        UPDATE t
           SET t.[CREATED_BY] = t.[CREATED_BY]
          FROM dbo.EMEA_MARINE_EXCESS AS t
         WHERE t.[EXCESS_NO] = @ExcessNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 10
        UPDATE t
           SET t.[CONTAINER_COUNT] = t.[CONTAINER_COUNT] + 1
          FROM dbo.EMEA_MARINE_EXCESS AS t
         WHERE t.[EXCESS_NO] = @ExcessNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        INSERT INTO dbo.AUDIT_LOG (TABLE_NAME, KEY_VALUE, USER_ID, LOGGED_AT)
        VALUES (N'EMEA_MARINE_EXCESS', @ExcessNo, @UserId, SYSUTCDATETIME());
        COMMIT TRANSACTION;
    END TRY
    BEGIN CATCH
        IF @@TRANCOUNT > 0 ROLLBACK TRANSACTION;
        THROW;
    END CATCH
END
GO
