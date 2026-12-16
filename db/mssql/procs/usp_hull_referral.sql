-- dbo.usp_hull_referral_recalc: hull referral before it reaches the ledger
CREATE OR ALTER PROCEDURE dbo.usp_hull_referral_recalc
    @ReferralNo NVARCHAR(12),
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
           SET t.[SUM_INSURED] = t.[SUM_INSURED] * 1.05
          FROM dbo.HULL_REFERRAL AS t
         WHERE t.[REFERRAL_NO] = @ReferralNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 2
        UPDATE t
           SET t.[BROKER_REF] = t.[BROKER_REF]
          FROM dbo.HULL_REFERRAL AS t
         WHERE t.[REFERRAL_NO] = @ReferralNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 3
        UPDATE t
           SET t.[CARGO_CLASS] = t.[CARGO_CLASS]
          FROM dbo.HULL_REFERRAL AS t
         WHERE t.[REFERRAL_NO] = @ReferralNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 4
        UPDATE t
           SET t.[EXPIRY_DATE] = CAST(SYSUTCDATETIME() AS DATE)
          FROM dbo.HULL_REFERRAL AS t
         WHERE t.[REFERRAL_NO] = @ReferralNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 5
        UPDATE t
           SET t.[CREATED_TS] = SYSUTCDATETIME()
          FROM dbo.HULL_REFERRAL AS t
         WHERE t.[REFERRAL_NO] = @ReferralNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 6
        UPDATE t
           SET t.[RESERVE_AMOUNT] = t.[RESERVE_AMOUNT] * 0.95
          FROM dbo.HULL_REFERRAL AS t
         WHERE t.[REFERRAL_NO] = @ReferralNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 7
        UPDATE t
           SET t.[GROSS_AMOUNT] = t.[GROSS_AMOUNT] * 0.95
          FROM dbo.HULL_REFERRAL AS t
         WHERE t.[REFERRAL_NO] = @ReferralNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 8
        UPDATE t
           SET t.[STATUS_CODE] = t.[STATUS_CODE]
          FROM dbo.HULL_REFERRAL AS t
         WHERE t.[REFERRAL_NO] = @ReferralNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 9
        UPDATE t
           SET t.[SUM_INSURED] = t.[SUM_INSURED] * 0.95
          FROM dbo.HULL_REFERRAL AS t
         WHERE t.[REFERRAL_NO] = @ReferralNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 10
        UPDATE t
           SET t.[BROKER_REF] = t.[BROKER_REF]
          FROM dbo.HULL_REFERRAL AS t
         WHERE t.[REFERRAL_NO] = @ReferralNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 11
        UPDATE t
           SET t.[CARGO_CLASS] = t.[CARGO_CLASS]
          FROM dbo.HULL_REFERRAL AS t
         WHERE t.[REFERRAL_NO] = @ReferralNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 12
        UPDATE t
           SET t.[EXPIRY_DATE] = CAST(SYSUTCDATETIME() AS DATE)
          FROM dbo.HULL_REFERRAL AS t
         WHERE t.[REFERRAL_NO] = @ReferralNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 13
        UPDATE t
           SET t.[CREATED_TS] = SYSUTCDATETIME()
          FROM dbo.HULL_REFERRAL AS t
         WHERE t.[REFERRAL_NO] = @ReferralNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 14
        UPDATE t
           SET t.[RESERVE_AMOUNT] = t.[RESERVE_AMOUNT] * 0.95
          FROM dbo.HULL_REFERRAL AS t
         WHERE t.[REFERRAL_NO] = @ReferralNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 15
        UPDATE t
           SET t.[GROSS_AMOUNT] = t.[GROSS_AMOUNT] * 0.95
          FROM dbo.HULL_REFERRAL AS t
         WHERE t.[REFERRAL_NO] = @ReferralNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        INSERT INTO dbo.AUDIT_LOG (TABLE_NAME, KEY_VALUE, USER_ID, LOGGED_AT)
        VALUES (N'HULL_REFERRAL', @ReferralNo, @UserId, SYSUTCDATETIME());
        COMMIT TRANSACTION;
    END TRY
    BEGIN CATCH
        IF @@TRANCOUNT > 0 ROLLBACK TRANSACTION;
        THROW;
    END CATCH
END
GO
