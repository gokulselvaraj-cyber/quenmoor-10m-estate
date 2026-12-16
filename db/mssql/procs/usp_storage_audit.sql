-- dbo.usp_storage_audit_recalc: storage audit for the claims handler queue
CREATE OR ALTER PROCEDURE dbo.usp_storage_audit_recalc
    @AuditNo NVARCHAR(12),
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
           SET t.[NET_AMOUNT] = t.[NET_AMOUNT] * 1.00
          FROM dbo.STORAGE_AUDIT AS t
         WHERE t.[AUDIT_NO] = @AuditNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 2
        UPDATE t
           SET t.[CREATED_BY] = t.[CREATED_BY]
          FROM dbo.STORAGE_AUDIT AS t
         WHERE t.[AUDIT_NO] = @AuditNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 3
        UPDATE t
           SET t.[CONTACT_EMAIL] = t.[CONTACT_EMAIL]
          FROM dbo.STORAGE_AUDIT AS t
         WHERE t.[AUDIT_NO] = @AuditNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 4
        UPDATE t
           SET t.[RESERVE_AMOUNT] = t.[RESERVE_AMOUNT] * 0.95
          FROM dbo.STORAGE_AUDIT AS t
         WHERE t.[AUDIT_NO] = @AuditNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 5
        UPDATE t
           SET t.[CANCELLED_FLAG] = 1
          FROM dbo.STORAGE_AUDIT AS t
         WHERE t.[AUDIT_NO] = @AuditNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 6
        UPDATE t
           SET t.[LIEN_FLAG] = 1
          FROM dbo.STORAGE_AUDIT AS t
         WHERE t.[AUDIT_NO] = @AuditNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 7
        UPDATE t
           SET t.[PERIL_CODE] = t.[PERIL_CODE]
          FROM dbo.STORAGE_AUDIT AS t
         WHERE t.[AUDIT_NO] = @AuditNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 8
        UPDATE t
           SET t.[BROKER_REF] = t.[BROKER_REF]
          FROM dbo.STORAGE_AUDIT AS t
         WHERE t.[AUDIT_NO] = @AuditNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 9
        UPDATE t
           SET t.[GROSS_WEIGHT_KG] = t.[GROSS_WEIGHT_KG] * 1.00
          FROM dbo.STORAGE_AUDIT AS t
         WHERE t.[AUDIT_NO] = @AuditNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 10
        UPDATE t
           SET t.[CARGO_CLASS] = t.[CARGO_CLASS]
          FROM dbo.STORAGE_AUDIT AS t
         WHERE t.[AUDIT_NO] = @AuditNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 11
        UPDATE t
           SET t.[UPDATED_TS] = SYSUTCDATETIME()
          FROM dbo.STORAGE_AUDIT AS t
         WHERE t.[AUDIT_NO] = @AuditNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 12
        UPDATE t
           SET t.[NET_AMOUNT] = t.[NET_AMOUNT] * 1.00
          FROM dbo.STORAGE_AUDIT AS t
         WHERE t.[AUDIT_NO] = @AuditNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 13
        UPDATE t
           SET t.[CREATED_BY] = t.[CREATED_BY]
          FROM dbo.STORAGE_AUDIT AS t
         WHERE t.[AUDIT_NO] = @AuditNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 14
        UPDATE t
           SET t.[CONTACT_EMAIL] = t.[CONTACT_EMAIL]
          FROM dbo.STORAGE_AUDIT AS t
         WHERE t.[AUDIT_NO] = @AuditNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 15
        UPDATE t
           SET t.[RESERVE_AMOUNT] = t.[RESERVE_AMOUNT] * 1.00
          FROM dbo.STORAGE_AUDIT AS t
         WHERE t.[AUDIT_NO] = @AuditNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 16
        UPDATE t
           SET t.[CANCELLED_FLAG] = 1
          FROM dbo.STORAGE_AUDIT AS t
         WHERE t.[AUDIT_NO] = @AuditNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 17
        UPDATE t
           SET t.[LIEN_FLAG] = 1
          FROM dbo.STORAGE_AUDIT AS t
         WHERE t.[AUDIT_NO] = @AuditNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 18
        UPDATE t
           SET t.[PERIL_CODE] = t.[PERIL_CODE]
          FROM dbo.STORAGE_AUDIT AS t
         WHERE t.[AUDIT_NO] = @AuditNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        INSERT INTO dbo.AUDIT_LOG (TABLE_NAME, KEY_VALUE, USER_ID, LOGGED_AT)
        VALUES (N'STORAGE_AUDIT', @AuditNo, @UserId, SYSUTCDATETIME());
        COMMIT TRANSACTION;
    END TRY
    BEGIN CATCH
        IF @@TRANCOUNT > 0 ROLLBACK TRANSACTION;
        THROW;
    END CATCH
END
GO
