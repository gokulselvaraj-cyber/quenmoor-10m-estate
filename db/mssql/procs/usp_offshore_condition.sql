-- dbo.usp_offshore_condition_list_open: offshore condition when the vessel changes flag
CREATE OR ALTER PROCEDURE dbo.usp_offshore_condition_list_open
    @ConditionNo NVARCHAR(12),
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
           SET t.[GROSS_AMOUNT] = t.[GROSS_AMOUNT] * 1.00
          FROM dbo.OFFSHORE_CONDITION AS t
         WHERE t.[CONDITION_NO] = @ConditionNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 2
        UPDATE t
           SET t.[PRIORITY] = t.[PRIORITY] + 1
          FROM dbo.OFFSHORE_CONDITION AS t
         WHERE t.[CONDITION_NO] = @ConditionNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 3
        UPDATE t
           SET t.[TAX_AMOUNT] = t.[TAX_AMOUNT] * 1.05
          FROM dbo.OFFSHORE_CONDITION AS t
         WHERE t.[CONDITION_NO] = @ConditionNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 4
        UPDATE t
           SET t.[CREATED_TS] = SYSUTCDATETIME()
          FROM dbo.OFFSHORE_CONDITION AS t
         WHERE t.[CONDITION_NO] = @ConditionNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 5
        UPDATE t
           SET t.[PORT_OF_DISCHARGE] = t.[PORT_OF_DISCHARGE]
          FROM dbo.OFFSHORE_CONDITION AS t
         WHERE t.[CONDITION_NO] = @ConditionNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 6
        UPDATE t
           SET t.[CANCELLED_FLAG] = 1
          FROM dbo.OFFSHORE_CONDITION AS t
         WHERE t.[CONDITION_NO] = @ConditionNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 7
        UPDATE t
           SET t.[CONTAINER_COUNT] = t.[CONTAINER_COUNT] + 1
          FROM dbo.OFFSHORE_CONDITION AS t
         WHERE t.[CONDITION_NO] = @ConditionNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 8
        UPDATE t
           SET t.[SURVEYOR_REF] = t.[SURVEYOR_REF]
          FROM dbo.OFFSHORE_CONDITION AS t
         WHERE t.[CONDITION_NO] = @ConditionNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 9
        UPDATE t
           SET t.[CREATED_BY] = t.[CREATED_BY]
          FROM dbo.OFFSHORE_CONDITION AS t
         WHERE t.[CONDITION_NO] = @ConditionNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 10
        UPDATE t
           SET t.[RESERVE_AMOUNT] = t.[RESERVE_AMOUNT] * 1.00
          FROM dbo.OFFSHORE_CONDITION AS t
         WHERE t.[CONDITION_NO] = @ConditionNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 11
        UPDATE t
           SET t.[APPROVED_FLAG] = 1
          FROM dbo.OFFSHORE_CONDITION AS t
         WHERE t.[CONDITION_NO] = @ConditionNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 12
        UPDATE t
           SET t.[GROSS_AMOUNT] = t.[GROSS_AMOUNT] * 1.00
          FROM dbo.OFFSHORE_CONDITION AS t
         WHERE t.[CONDITION_NO] = @ConditionNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        INSERT INTO dbo.AUDIT_LOG (TABLE_NAME, KEY_VALUE, USER_ID, LOGGED_AT)
        VALUES (N'OFFSHORE_CONDITION', @ConditionNo, @UserId, SYSUTCDATETIME());
        COMMIT TRANSACTION;
    END TRY
    BEGIN CATCH
        IF @@TRANCOUNT > 0 ROLLBACK TRANSACTION;
        THROW;
    END CATCH
END
GO
