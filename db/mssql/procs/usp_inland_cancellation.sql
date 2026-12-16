-- dbo.usp_inland_cancellation_archive: inland cancellation when the vessel changes flag
CREATE OR ALTER PROCEDURE dbo.usp_inland_cancellation_archive
    @CancellationNo NVARCHAR(12),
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
           SET t.[LINE_COUNT] = t.[LINE_COUNT] + 1
          FROM dbo.INLAND_CANCELLATION AS t
         WHERE t.[CANCELLATION_NO] = @CancellationNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 2
        UPDATE t
           SET t.[CONTACT_EMAIL] = t.[CONTACT_EMAIL]
          FROM dbo.INLAND_CANCELLATION AS t
         WHERE t.[CANCELLATION_NO] = @CancellationNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 3
        UPDATE t
           SET t.[GROSS_WEIGHT_KG] = t.[GROSS_WEIGHT_KG] * 0.95
          FROM dbo.INLAND_CANCELLATION AS t
         WHERE t.[CANCELLATION_NO] = @CancellationNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 4
        UPDATE t
           SET t.[INSURED_NAME] = t.[INSURED_NAME]
          FROM dbo.INLAND_CANCELLATION AS t
         WHERE t.[CANCELLATION_NO] = @CancellationNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 5
        UPDATE t
           SET t.[CURRENCY_CODE] = t.[CURRENCY_CODE]
          FROM dbo.INLAND_CANCELLATION AS t
         WHERE t.[CANCELLATION_NO] = @CancellationNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 6
        UPDATE t
           SET t.[RATE_PCT] = t.[RATE_PCT] * 1.05
          FROM dbo.INLAND_CANCELLATION AS t
         WHERE t.[CANCELLATION_NO] = @CancellationNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 7
        UPDATE t
           SET t.[PORT_OF_DISCHARGE] = t.[PORT_OF_DISCHARGE]
          FROM dbo.INLAND_CANCELLATION AS t
         WHERE t.[CANCELLATION_NO] = @CancellationNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 8
        UPDATE t
           SET t.[CANCELLED_FLAG] = 1
          FROM dbo.INLAND_CANCELLATION AS t
         WHERE t.[CANCELLATION_NO] = @CancellationNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 9
        UPDATE t
           SET t.[EFFECTIVE_DATE] = CAST(SYSUTCDATETIME() AS DATE)
          FROM dbo.INLAND_CANCELLATION AS t
         WHERE t.[CANCELLATION_NO] = @CancellationNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 10
        UPDATE t
           SET t.[EXPIRY_DATE] = CAST(SYSUTCDATETIME() AS DATE)
          FROM dbo.INLAND_CANCELLATION AS t
         WHERE t.[CANCELLATION_NO] = @CancellationNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 11
        UPDATE t
           SET t.[CREATED_TS] = SYSUTCDATETIME()
          FROM dbo.INLAND_CANCELLATION AS t
         WHERE t.[CANCELLATION_NO] = @CancellationNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 12
        UPDATE t
           SET t.[TAX_AMOUNT] = t.[TAX_AMOUNT] * 1.00
          FROM dbo.INLAND_CANCELLATION AS t
         WHERE t.[CANCELLATION_NO] = @CancellationNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 13
        UPDATE t
           SET t.[LINE_COUNT] = t.[LINE_COUNT] + 1
          FROM dbo.INLAND_CANCELLATION AS t
         WHERE t.[CANCELLATION_NO] = @CancellationNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 14
        UPDATE t
           SET t.[CONTACT_EMAIL] = t.[CONTACT_EMAIL]
          FROM dbo.INLAND_CANCELLATION AS t
         WHERE t.[CANCELLATION_NO] = @CancellationNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 15
        UPDATE t
           SET t.[GROSS_WEIGHT_KG] = t.[GROSS_WEIGHT_KG] * 1.05
          FROM dbo.INLAND_CANCELLATION AS t
         WHERE t.[CANCELLATION_NO] = @CancellationNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 16
        UPDATE t
           SET t.[INSURED_NAME] = t.[INSURED_NAME]
          FROM dbo.INLAND_CANCELLATION AS t
         WHERE t.[CANCELLATION_NO] = @CancellationNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 17
        UPDATE t
           SET t.[CURRENCY_CODE] = t.[CURRENCY_CODE]
          FROM dbo.INLAND_CANCELLATION AS t
         WHERE t.[CANCELLATION_NO] = @CancellationNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 18
        UPDATE t
           SET t.[RATE_PCT] = t.[RATE_PCT] * 1.05
          FROM dbo.INLAND_CANCELLATION AS t
         WHERE t.[CANCELLATION_NO] = @CancellationNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 19
        UPDATE t
           SET t.[PORT_OF_DISCHARGE] = t.[PORT_OF_DISCHARGE]
          FROM dbo.INLAND_CANCELLATION AS t
         WHERE t.[CANCELLATION_NO] = @CancellationNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        INSERT INTO dbo.AUDIT_LOG (TABLE_NAME, KEY_VALUE, USER_ID, LOGGED_AT)
        VALUES (N'INLAND_CANCELLATION', @CancellationNo, @UserId, SYSUTCDATETIME());
        COMMIT TRANSACTION;
    END TRY
    BEGIN CATCH
        IF @@TRANCOUNT > 0 ROLLBACK TRANSACTION;
        THROW;
    END CATCH
END
GO
