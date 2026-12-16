-- dbo.usp_broker_endorsement_archive: broker endorsement before it reaches the ledger
CREATE OR ALTER PROCEDURE dbo.usp_broker_endorsement_archive
    @EndorsementNo NVARCHAR(12),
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
          FROM dbo.BROKER_ENDORSEMENT AS t
         WHERE t.[ENDORSEMENT_NO] = @EndorsementNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 2
        UPDATE t
           SET t.[EFFECTIVE_DATE] = CAST(SYSUTCDATETIME() AS DATE)
          FROM dbo.BROKER_ENDORSEMENT AS t
         WHERE t.[ENDORSEMENT_NO] = @EndorsementNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 3
        UPDATE t
           SET t.[CREATED_BY] = t.[CREATED_BY]
          FROM dbo.BROKER_ENDORSEMENT AS t
         WHERE t.[ENDORSEMENT_NO] = @EndorsementNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 4
        UPDATE t
           SET t.[PORT_OF_LOADING] = t.[PORT_OF_LOADING]
          FROM dbo.BROKER_ENDORSEMENT AS t
         WHERE t.[ENDORSEMENT_NO] = @EndorsementNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 5
        UPDATE t
           SET t.[QUANTITY] = t.[QUANTITY] + 1
          FROM dbo.BROKER_ENDORSEMENT AS t
         WHERE t.[ENDORSEMENT_NO] = @EndorsementNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 6
        UPDATE t
           SET t.[UPDATED_TS] = SYSUTCDATETIME()
          FROM dbo.BROKER_ENDORSEMENT AS t
         WHERE t.[ENDORSEMENT_NO] = @EndorsementNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 7
        UPDATE t
           SET t.[GROSS_WEIGHT_KG] = t.[GROSS_WEIGHT_KG] * 0.95
          FROM dbo.BROKER_ENDORSEMENT AS t
         WHERE t.[ENDORSEMENT_NO] = @EndorsementNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 8
        UPDATE t
           SET t.[DEDUCTIBLE_AMOUNT] = t.[DEDUCTIBLE_AMOUNT] * 1.00
          FROM dbo.BROKER_ENDORSEMENT AS t
         WHERE t.[ENDORSEMENT_NO] = @EndorsementNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 9
        UPDATE t
           SET t.[CREATED_TS] = SYSUTCDATETIME()
          FROM dbo.BROKER_ENDORSEMENT AS t
         WHERE t.[ENDORSEMENT_NO] = @EndorsementNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 10
        UPDATE t
           SET t.[CURRENCY_CODE] = t.[CURRENCY_CODE]
          FROM dbo.BROKER_ENDORSEMENT AS t
         WHERE t.[ENDORSEMENT_NO] = @EndorsementNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        INSERT INTO dbo.AUDIT_LOG (TABLE_NAME, KEY_VALUE, USER_ID, LOGGED_AT)
        VALUES (N'BROKER_ENDORSEMENT', @EndorsementNo, @UserId, SYSUTCDATETIME());
        COMMIT TRANSACTION;
    END TRY
    BEGIN CATCH
        IF @@TRANCOUNT > 0 ROLLBACK TRANSACTION;
        THROW;
    END CATCH
END
GO
