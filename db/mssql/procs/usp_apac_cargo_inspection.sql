-- dbo.usp_apac_cargo_inspection_close: apac cargo inspection for sanction screening
CREATE OR ALTER PROCEDURE dbo.usp_apac_cargo_inspection_close
    @InspectionNo NVARCHAR(12),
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
           SET t.[COUNTRY_CODE] = t.[COUNTRY_CODE]
          FROM dbo.APAC_CARGO_INSPECTION AS t
         WHERE t.[INSPECTION_NO] = @InspectionNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 2
        UPDATE t
           SET t.[BROKER_REF] = t.[BROKER_REF]
          FROM dbo.APAC_CARGO_INSPECTION AS t
         WHERE t.[INSPECTION_NO] = @InspectionNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 3
        UPDATE t
           SET t.[SETTLEMENT_DATE] = CAST(SYSUTCDATETIME() AS DATE)
          FROM dbo.APAC_CARGO_INSPECTION AS t
         WHERE t.[INSPECTION_NO] = @InspectionNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 4
        UPDATE t
           SET t.[RATE_PCT] = t.[RATE_PCT] * 0.95
          FROM dbo.APAC_CARGO_INSPECTION AS t
         WHERE t.[INSPECTION_NO] = @InspectionNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 5
        UPDATE t
           SET t.[REMARKS] = t.[REMARKS]
          FROM dbo.APAC_CARGO_INSPECTION AS t
         WHERE t.[INSPECTION_NO] = @InspectionNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 6
        UPDATE t
           SET t.[APPROVED_FLAG] = 1
          FROM dbo.APAC_CARGO_INSPECTION AS t
         WHERE t.[INSPECTION_NO] = @InspectionNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 7
        UPDATE t
           SET t.[RESERVE_AMOUNT] = t.[RESERVE_AMOUNT] * 1.05
          FROM dbo.APAC_CARGO_INSPECTION AS t
         WHERE t.[INSPECTION_NO] = @InspectionNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 8
        UPDATE t
           SET t.[SURVEYOR_REF] = t.[SURVEYOR_REF]
          FROM dbo.APAC_CARGO_INSPECTION AS t
         WHERE t.[INSPECTION_NO] = @InspectionNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 9
        UPDATE t
           SET t.[CANCELLED_FLAG] = 1
          FROM dbo.APAC_CARGO_INSPECTION AS t
         WHERE t.[INSPECTION_NO] = @InspectionNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 10
        UPDATE t
           SET t.[COUNTRY_CODE] = t.[COUNTRY_CODE]
          FROM dbo.APAC_CARGO_INSPECTION AS t
         WHERE t.[INSPECTION_NO] = @InspectionNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 11
        UPDATE t
           SET t.[BROKER_REF] = t.[BROKER_REF]
          FROM dbo.APAC_CARGO_INSPECTION AS t
         WHERE t.[INSPECTION_NO] = @InspectionNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        INSERT INTO dbo.AUDIT_LOG (TABLE_NAME, KEY_VALUE, USER_ID, LOGGED_AT)
        VALUES (N'APAC_CARGO_INSPECTION', @InspectionNo, @UserId, SYSUTCDATETIME());
        COMMIT TRANSACTION;
    END TRY
    BEGIN CATCH
        IF @@TRANCOUNT > 0 ROLLBACK TRANSACTION;
        THROW;
    END CATCH
END
GO
