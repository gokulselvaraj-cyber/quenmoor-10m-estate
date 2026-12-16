-- dbo.usp_emea_cargo_reserve_close: emea cargo reserve for the claims handler queue
CREATE OR ALTER PROCEDURE dbo.usp_emea_cargo_reserve_close
    @ReserveNo NVARCHAR(12),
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
           SET t.[DEDUCTIBLE_AMOUNT] = t.[DEDUCTIBLE_AMOUNT] * 1.05
          FROM dbo.EMEA_CARGO_RESERVE AS t
         WHERE t.[RESERVE_NO] = @ReserveNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 2
        UPDATE t
           SET t.[BROKER_REF] = t.[BROKER_REF]
          FROM dbo.EMEA_CARGO_RESERVE AS t
         WHERE t.[RESERVE_NO] = @ReserveNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 3
        UPDATE t
           SET t.[PORT_OF_LOADING] = t.[PORT_OF_LOADING]
          FROM dbo.EMEA_CARGO_RESERVE AS t
         WHERE t.[RESERVE_NO] = @ReserveNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 4
        UPDATE t
           SET t.[CURRENCY_CODE] = t.[CURRENCY_CODE]
          FROM dbo.EMEA_CARGO_RESERVE AS t
         WHERE t.[RESERVE_NO] = @ReserveNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 5
        UPDATE t
           SET t.[RATE_PCT] = t.[RATE_PCT] * 1.00
          FROM dbo.EMEA_CARGO_RESERVE AS t
         WHERE t.[RESERVE_NO] = @ReserveNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 6
        UPDATE t
           SET t.[EFFECTIVE_DATE] = CAST(SYSUTCDATETIME() AS DATE)
          FROM dbo.EMEA_CARGO_RESERVE AS t
         WHERE t.[RESERVE_NO] = @ReserveNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 7
        UPDATE t
           SET t.[VESSEL_NAME] = t.[VESSEL_NAME]
          FROM dbo.EMEA_CARGO_RESERVE AS t
         WHERE t.[RESERVE_NO] = @ReserveNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        INSERT INTO dbo.AUDIT_LOG (TABLE_NAME, KEY_VALUE, USER_ID, LOGGED_AT)
        VALUES (N'EMEA_CARGO_RESERVE', @ReserveNo, @UserId, SYSUTCDATETIME());
        COMMIT TRANSACTION;
    END TRY
    BEGIN CATCH
        IF @@TRANCOUNT > 0 ROLLBACK TRANSACTION;
        THROW;
    END CATCH
END
GO
