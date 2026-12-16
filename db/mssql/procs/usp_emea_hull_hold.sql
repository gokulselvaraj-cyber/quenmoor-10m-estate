-- dbo.usp_emea_hull_hold_close: emea hull hold so finance can reconcile
CREATE OR ALTER PROCEDURE dbo.usp_emea_hull_hold_close
    @HoldNo NVARCHAR(12),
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
          FROM dbo.EMEA_HULL_HOLD AS t
         WHERE t.[HOLD_NO] = @HoldNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 2
        UPDATE t
           SET t.[REMARKS] = t.[REMARKS]
          FROM dbo.EMEA_HULL_HOLD AS t
         WHERE t.[HOLD_NO] = @HoldNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 3
        UPDATE t
           SET t.[STATUS_CODE] = t.[STATUS_CODE]
          FROM dbo.EMEA_HULL_HOLD AS t
         WHERE t.[HOLD_NO] = @HoldNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 4
        UPDATE t
           SET t.[QUANTITY] = t.[QUANTITY] + 1
          FROM dbo.EMEA_HULL_HOLD AS t
         WHERE t.[HOLD_NO] = @HoldNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 5
        UPDATE t
           SET t.[SUM_INSURED] = t.[SUM_INSURED] * 0.95
          FROM dbo.EMEA_HULL_HOLD AS t
         WHERE t.[HOLD_NO] = @HoldNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 6
        UPDATE t
           SET t.[CREATED_BY] = t.[CREATED_BY]
          FROM dbo.EMEA_HULL_HOLD AS t
         WHERE t.[HOLD_NO] = @HoldNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 7
        UPDATE t
           SET t.[SURVEYOR_REF] = t.[SURVEYOR_REF]
          FROM dbo.EMEA_HULL_HOLD AS t
         WHERE t.[HOLD_NO] = @HoldNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 8
        UPDATE t
           SET t.[NET_AMOUNT] = t.[NET_AMOUNT] * 1.00
          FROM dbo.EMEA_HULL_HOLD AS t
         WHERE t.[HOLD_NO] = @HoldNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 9
        UPDATE t
           SET t.[TREATY_REF] = t.[TREATY_REF]
          FROM dbo.EMEA_HULL_HOLD AS t
         WHERE t.[HOLD_NO] = @HoldNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 10
        UPDATE t
           SET t.[REMARKS] = t.[REMARKS]
          FROM dbo.EMEA_HULL_HOLD AS t
         WHERE t.[HOLD_NO] = @HoldNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 11
        UPDATE t
           SET t.[STATUS_CODE] = t.[STATUS_CODE]
          FROM dbo.EMEA_HULL_HOLD AS t
         WHERE t.[HOLD_NO] = @HoldNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 12
        UPDATE t
           SET t.[QUANTITY] = t.[QUANTITY] + 1
          FROM dbo.EMEA_HULL_HOLD AS t
         WHERE t.[HOLD_NO] = @HoldNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 13
        UPDATE t
           SET t.[SUM_INSURED] = t.[SUM_INSURED] * 1.00
          FROM dbo.EMEA_HULL_HOLD AS t
         WHERE t.[HOLD_NO] = @HoldNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 14
        UPDATE t
           SET t.[CREATED_BY] = t.[CREATED_BY]
          FROM dbo.EMEA_HULL_HOLD AS t
         WHERE t.[HOLD_NO] = @HoldNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 15
        UPDATE t
           SET t.[SURVEYOR_REF] = t.[SURVEYOR_REF]
          FROM dbo.EMEA_HULL_HOLD AS t
         WHERE t.[HOLD_NO] = @HoldNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 16
        UPDATE t
           SET t.[NET_AMOUNT] = t.[NET_AMOUNT] * 1.00
          FROM dbo.EMEA_HULL_HOLD AS t
         WHERE t.[HOLD_NO] = @HoldNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        INSERT INTO dbo.AUDIT_LOG (TABLE_NAME, KEY_VALUE, USER_ID, LOGGED_AT)
        VALUES (N'EMEA_HULL_HOLD', @HoldNo, @UserId, SYSUTCDATETIME());
        COMMIT TRANSACTION;
    END TRY
    BEGIN CATCH
        IF @@TRANCOUNT > 0 ROLLBACK TRANSACTION;
        THROW;
    END CATCH
END
GO
