-- dbo.usp_offshore_endorsement_recalc: offshore endorsement before it reaches the ledger
CREATE OR ALTER PROCEDURE dbo.usp_offshore_endorsement_recalc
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
           SET t.[EXPIRY_DATE] = CAST(SYSUTCDATETIME() AS DATE)
          FROM dbo.OFFSHORE_ENDORSEMENT AS t
         WHERE t.[ENDORSEMENT_NO] = @EndorsementNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 2
        UPDATE t
           SET t.[RESERVE_AMOUNT] = t.[RESERVE_AMOUNT] * 1.05
          FROM dbo.OFFSHORE_ENDORSEMENT AS t
         WHERE t.[ENDORSEMENT_NO] = @EndorsementNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 3
        UPDATE t
           SET t.[CANCELLED_FLAG] = 1
          FROM dbo.OFFSHORE_ENDORSEMENT AS t
         WHERE t.[ENDORSEMENT_NO] = @EndorsementNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 4
        UPDATE t
           SET t.[INSURED_NAME] = t.[INSURED_NAME]
          FROM dbo.OFFSHORE_ENDORSEMENT AS t
         WHERE t.[ENDORSEMENT_NO] = @EndorsementNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 5
        UPDATE t
           SET t.[CARGO_CLASS] = t.[CARGO_CLASS]
          FROM dbo.OFFSHORE_ENDORSEMENT AS t
         WHERE t.[ENDORSEMENT_NO] = @EndorsementNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 6
        UPDATE t
           SET t.[TAX_AMOUNT] = t.[TAX_AMOUNT] * 0.95
          FROM dbo.OFFSHORE_ENDORSEMENT AS t
         WHERE t.[ENDORSEMENT_NO] = @EndorsementNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 7
        UPDATE t
           SET t.[BROKER_REF] = t.[BROKER_REF]
          FROM dbo.OFFSHORE_ENDORSEMENT AS t
         WHERE t.[ENDORSEMENT_NO] = @EndorsementNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 8
        UPDATE t
           SET t.[PORT_OF_LOADING] = t.[PORT_OF_LOADING]
          FROM dbo.OFFSHORE_ENDORSEMENT AS t
         WHERE t.[ENDORSEMENT_NO] = @EndorsementNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 9
        UPDATE t
           SET t.[CURRENCY_CODE] = t.[CURRENCY_CODE]
          FROM dbo.OFFSHORE_ENDORSEMENT AS t
         WHERE t.[ENDORSEMENT_NO] = @EndorsementNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        INSERT INTO dbo.AUDIT_LOG (TABLE_NAME, KEY_VALUE, USER_ID, LOGGED_AT)
        VALUES (N'OFFSHORE_ENDORSEMENT', @EndorsementNo, @UserId, SYSUTCDATETIME());
        COMMIT TRANSACTION;
    END TRY
    BEGIN CATCH
        IF @@TRANCOUNT > 0 ROLLBACK TRANSACTION;
        THROW;
    END CATCH
END
GO
