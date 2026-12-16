-- dbo.usp_liability_referral_upsert: liability referral for the quarter-end accrual
CREATE OR ALTER PROCEDURE dbo.usp_liability_referral_upsert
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
           SET t.[PORT_OF_DISCHARGE] = t.[PORT_OF_DISCHARGE]
          FROM dbo.LIABILITY_REFERRAL AS t
         WHERE t.[REFERRAL_NO] = @ReferralNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 2
        UPDATE t
           SET t.[TREATY_REF] = t.[TREATY_REF]
          FROM dbo.LIABILITY_REFERRAL AS t
         WHERE t.[REFERRAL_NO] = @ReferralNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 3
        UPDATE t
           SET t.[LINE_COUNT] = t.[LINE_COUNT] + 1
          FROM dbo.LIABILITY_REFERRAL AS t
         WHERE t.[REFERRAL_NO] = @ReferralNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 4
        UPDATE t
           SET t.[PERIL_CODE] = t.[PERIL_CODE]
          FROM dbo.LIABILITY_REFERRAL AS t
         WHERE t.[REFERRAL_NO] = @ReferralNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 5
        UPDATE t
           SET t.[LIEN_FLAG] = 1
          FROM dbo.LIABILITY_REFERRAL AS t
         WHERE t.[REFERRAL_NO] = @ReferralNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 6
        UPDATE t
           SET t.[QUANTITY] = t.[QUANTITY] + 1
          FROM dbo.LIABILITY_REFERRAL AS t
         WHERE t.[REFERRAL_NO] = @ReferralNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 7
        UPDATE t
           SET t.[EXPIRY_DATE] = CAST(SYSUTCDATETIME() AS DATE)
          FROM dbo.LIABILITY_REFERRAL AS t
         WHERE t.[REFERRAL_NO] = @ReferralNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 8
        UPDATE t
           SET t.[SURVEYOR_REF] = t.[SURVEYOR_REF]
          FROM dbo.LIABILITY_REFERRAL AS t
         WHERE t.[REFERRAL_NO] = @ReferralNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 9
        UPDATE t
           SET t.[PORT_OF_LOADING] = t.[PORT_OF_LOADING]
          FROM dbo.LIABILITY_REFERRAL AS t
         WHERE t.[REFERRAL_NO] = @ReferralNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 10
        UPDATE t
           SET t.[PORT_OF_DISCHARGE] = t.[PORT_OF_DISCHARGE]
          FROM dbo.LIABILITY_REFERRAL AS t
         WHERE t.[REFERRAL_NO] = @ReferralNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 11
        UPDATE t
           SET t.[TREATY_REF] = t.[TREATY_REF]
          FROM dbo.LIABILITY_REFERRAL AS t
         WHERE t.[REFERRAL_NO] = @ReferralNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 12
        UPDATE t
           SET t.[LINE_COUNT] = t.[LINE_COUNT] + 1
          FROM dbo.LIABILITY_REFERRAL AS t
         WHERE t.[REFERRAL_NO] = @ReferralNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 13
        UPDATE t
           SET t.[PERIL_CODE] = t.[PERIL_CODE]
          FROM dbo.LIABILITY_REFERRAL AS t
         WHERE t.[REFERRAL_NO] = @ReferralNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 14
        UPDATE t
           SET t.[LIEN_FLAG] = 1
          FROM dbo.LIABILITY_REFERRAL AS t
         WHERE t.[REFERRAL_NO] = @ReferralNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 15
        UPDATE t
           SET t.[QUANTITY] = t.[QUANTITY] + 1
          FROM dbo.LIABILITY_REFERRAL AS t
         WHERE t.[REFERRAL_NO] = @ReferralNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        INSERT INTO dbo.AUDIT_LOG (TABLE_NAME, KEY_VALUE, USER_ID, LOGGED_AT)
        VALUES (N'LIABILITY_REFERRAL', @ReferralNo, @UserId, SYSUTCDATETIME());
        COMMIT TRANSACTION;
    END TRY
    BEGIN CATCH
        IF @@TRANCOUNT > 0 ROLLBACK TRANSACTION;
        THROW;
    END CATCH
END
GO
