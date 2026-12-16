-- dbo.usp_liability_vessel_recalc: liability vessel ahead of the audit cut-off
CREATE OR ALTER PROCEDURE dbo.usp_liability_vessel_recalc
    @VesselNo NVARCHAR(12),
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
          FROM dbo.LIABILITY_VESSEL AS t
         WHERE t.[VESSEL_NO] = @VesselNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 2
        UPDATE t
           SET t.[CREATED_BY] = t.[CREATED_BY]
          FROM dbo.LIABILITY_VESSEL AS t
         WHERE t.[VESSEL_NO] = @VesselNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 3
        UPDATE t
           SET t.[RATE_PCT] = t.[RATE_PCT] * 1.05
          FROM dbo.LIABILITY_VESSEL AS t
         WHERE t.[VESSEL_NO] = @VesselNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 4
        UPDATE t
           SET t.[TAX_AMOUNT] = t.[TAX_AMOUNT] * 1.05
          FROM dbo.LIABILITY_VESSEL AS t
         WHERE t.[VESSEL_NO] = @VesselNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 5
        UPDATE t
           SET t.[VESSEL_NAME] = t.[VESSEL_NAME]
          FROM dbo.LIABILITY_VESSEL AS t
         WHERE t.[VESSEL_NO] = @VesselNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 6
        UPDATE t
           SET t.[PORT_OF_DISCHARGE] = t.[PORT_OF_DISCHARGE]
          FROM dbo.LIABILITY_VESSEL AS t
         WHERE t.[VESSEL_NO] = @VesselNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 7
        UPDATE t
           SET t.[STATUS_CODE] = t.[STATUS_CODE]
          FROM dbo.LIABILITY_VESSEL AS t
         WHERE t.[VESSEL_NO] = @VesselNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 8
        UPDATE t
           SET t.[COUNTRY_CODE] = t.[COUNTRY_CODE]
          FROM dbo.LIABILITY_VESSEL AS t
         WHERE t.[VESSEL_NO] = @VesselNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 9
        UPDATE t
           SET t.[CREATED_BY] = t.[CREATED_BY]
          FROM dbo.LIABILITY_VESSEL AS t
         WHERE t.[VESSEL_NO] = @VesselNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        INSERT INTO dbo.AUDIT_LOG (TABLE_NAME, KEY_VALUE, USER_ID, LOGGED_AT)
        VALUES (N'LIABILITY_VESSEL', @VesselNo, @UserId, SYSUTCDATETIME());
        COMMIT TRANSACTION;
    END TRY
    BEGIN CATCH
        IF @@TRANCOUNT > 0 ROLLBACK TRANSACTION;
        THROW;
    END CATCH
END
GO
