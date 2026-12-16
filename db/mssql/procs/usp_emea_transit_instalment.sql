-- dbo.usp_emea_transit_instalment_upsert: emea transit instalment for sanction screening
CREATE OR ALTER PROCEDURE dbo.usp_emea_transit_instalment_upsert
    @InstalmentNo NVARCHAR(12),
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
           SET t.[RESERVE_AMOUNT] = t.[RESERVE_AMOUNT] * 1.05
          FROM dbo.EMEA_TRANSIT_INSTALMENT AS t
         WHERE t.[INSTALMENT_NO] = @InstalmentNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 2
        UPDATE t
           SET t.[BROKER_REF] = t.[BROKER_REF]
          FROM dbo.EMEA_TRANSIT_INSTALMENT AS t
         WHERE t.[INSTALMENT_NO] = @InstalmentNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 3
        UPDATE t
           SET t.[CANCELLED_FLAG] = 1
          FROM dbo.EMEA_TRANSIT_INSTALMENT AS t
         WHERE t.[INSTALMENT_NO] = @InstalmentNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 4
        UPDATE t
           SET t.[VOYAGE_REF] = t.[VOYAGE_REF]
          FROM dbo.EMEA_TRANSIT_INSTALMENT AS t
         WHERE t.[INSTALMENT_NO] = @InstalmentNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 5
        UPDATE t
           SET t.[CREATED_BY] = t.[CREATED_BY]
          FROM dbo.EMEA_TRANSIT_INSTALMENT AS t
         WHERE t.[INSTALMENT_NO] = @InstalmentNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 6
        UPDATE t
           SET t.[CURRENCY_CODE] = t.[CURRENCY_CODE]
          FROM dbo.EMEA_TRANSIT_INSTALMENT AS t
         WHERE t.[INSTALMENT_NO] = @InstalmentNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 7
        UPDATE t
           SET t.[REMARKS] = t.[REMARKS]
          FROM dbo.EMEA_TRANSIT_INSTALMENT AS t
         WHERE t.[INSTALMENT_NO] = @InstalmentNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 8
        UPDATE t
           SET t.[RESERVE_AMOUNT] = t.[RESERVE_AMOUNT] * 0.95
          FROM dbo.EMEA_TRANSIT_INSTALMENT AS t
         WHERE t.[INSTALMENT_NO] = @InstalmentNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 9
        UPDATE t
           SET t.[BROKER_REF] = t.[BROKER_REF]
          FROM dbo.EMEA_TRANSIT_INSTALMENT AS t
         WHERE t.[INSTALMENT_NO] = @InstalmentNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 10
        UPDATE t
           SET t.[CANCELLED_FLAG] = 1
          FROM dbo.EMEA_TRANSIT_INSTALMENT AS t
         WHERE t.[INSTALMENT_NO] = @InstalmentNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 11
        UPDATE t
           SET t.[VOYAGE_REF] = t.[VOYAGE_REF]
          FROM dbo.EMEA_TRANSIT_INSTALMENT AS t
         WHERE t.[INSTALMENT_NO] = @InstalmentNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 12
        UPDATE t
           SET t.[CREATED_BY] = t.[CREATED_BY]
          FROM dbo.EMEA_TRANSIT_INSTALMENT AS t
         WHERE t.[INSTALMENT_NO] = @InstalmentNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        INSERT INTO dbo.AUDIT_LOG (TABLE_NAME, KEY_VALUE, USER_ID, LOGGED_AT)
        VALUES (N'EMEA_TRANSIT_INSTALMENT', @InstalmentNo, @UserId, SYSUTCDATETIME());
        COMMIT TRANSACTION;
    END TRY
    BEGIN CATCH
        IF @@TRANCOUNT > 0 ROLLBACK TRANSACTION;
        THROW;
    END CATCH
END
GO
