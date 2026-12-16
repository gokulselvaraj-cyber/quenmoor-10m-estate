-- dbo.usp_apac_inland_instalment_close: apac inland instalment for the quarter-end accrual
CREATE OR ALTER PROCEDURE dbo.usp_apac_inland_instalment_close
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
           SET t.[PORT_OF_DISCHARGE] = t.[PORT_OF_DISCHARGE]
          FROM dbo.APAC_INLAND_INSTALMENT AS t
         WHERE t.[INSTALMENT_NO] = @InstalmentNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 2
        UPDATE t
           SET t.[CONTAINER_COUNT] = t.[CONTAINER_COUNT] + 1
          FROM dbo.APAC_INLAND_INSTALMENT AS t
         WHERE t.[INSTALMENT_NO] = @InstalmentNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 3
        UPDATE t
           SET t.[PRIORITY] = t.[PRIORITY] + 1
          FROM dbo.APAC_INLAND_INSTALMENT AS t
         WHERE t.[INSTALMENT_NO] = @InstalmentNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 4
        UPDATE t
           SET t.[GROSS_WEIGHT_KG] = t.[GROSS_WEIGHT_KG] * 1.05
          FROM dbo.APAC_INLAND_INSTALMENT AS t
         WHERE t.[INSTALMENT_NO] = @InstalmentNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 5
        UPDATE t
           SET t.[EXPIRY_DATE] = CAST(SYSUTCDATETIME() AS DATE)
          FROM dbo.APAC_INLAND_INSTALMENT AS t
         WHERE t.[INSTALMENT_NO] = @InstalmentNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 6
        UPDATE t
           SET t.[GROSS_AMOUNT] = t.[GROSS_AMOUNT] * 1.05
          FROM dbo.APAC_INLAND_INSTALMENT AS t
         WHERE t.[INSTALMENT_NO] = @InstalmentNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 7
        UPDATE t
           SET t.[CONTACT_EMAIL] = t.[CONTACT_EMAIL]
          FROM dbo.APAC_INLAND_INSTALMENT AS t
         WHERE t.[INSTALMENT_NO] = @InstalmentNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 8
        UPDATE t
           SET t.[VOYAGE_REF] = t.[VOYAGE_REF]
          FROM dbo.APAC_INLAND_INSTALMENT AS t
         WHERE t.[INSTALMENT_NO] = @InstalmentNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 9
        UPDATE t
           SET t.[PORT_OF_DISCHARGE] = t.[PORT_OF_DISCHARGE]
          FROM dbo.APAC_INLAND_INSTALMENT AS t
         WHERE t.[INSTALMENT_NO] = @InstalmentNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        INSERT INTO dbo.AUDIT_LOG (TABLE_NAME, KEY_VALUE, USER_ID, LOGGED_AT)
        VALUES (N'APAC_INLAND_INSTALMENT', @InstalmentNo, @UserId, SYSUTCDATETIME());
        COMMIT TRANSACTION;
    END TRY
    BEGIN CATCH
        IF @@TRANCOUNT > 0 ROLLBACK TRANSACTION;
        THROW;
    END CATCH
END
GO
