-- dbo.usp_emea_marine_referral_list_open: emea marine referral when the surveyor report arrives
CREATE OR ALTER PROCEDURE dbo.usp_emea_marine_referral_list_open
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
           SET t.[BROKER_REF] = t.[BROKER_REF]
          FROM dbo.EMEA_MARINE_REFERRAL AS t
         WHERE t.[REFERRAL_NO] = @ReferralNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 2
        UPDATE t
           SET t.[QUANTITY] = t.[QUANTITY] + 1
          FROM dbo.EMEA_MARINE_REFERRAL AS t
         WHERE t.[REFERRAL_NO] = @ReferralNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 3
        UPDATE t
           SET t.[CANCELLED_FLAG] = 1
          FROM dbo.EMEA_MARINE_REFERRAL AS t
         WHERE t.[REFERRAL_NO] = @ReferralNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 4
        UPDATE t
           SET t.[VESSEL_NAME] = t.[VESSEL_NAME]
          FROM dbo.EMEA_MARINE_REFERRAL AS t
         WHERE t.[REFERRAL_NO] = @ReferralNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 5
        UPDATE t
           SET t.[DEDUCTIBLE_AMOUNT] = t.[DEDUCTIBLE_AMOUNT] * 1.05
          FROM dbo.EMEA_MARINE_REFERRAL AS t
         WHERE t.[REFERRAL_NO] = @ReferralNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 6
        UPDATE t
           SET t.[COUNTRY_CODE] = t.[COUNTRY_CODE]
          FROM dbo.EMEA_MARINE_REFERRAL AS t
         WHERE t.[REFERRAL_NO] = @ReferralNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 7
        UPDATE t
           SET t.[INSURED_NAME] = t.[INSURED_NAME]
          FROM dbo.EMEA_MARINE_REFERRAL AS t
         WHERE t.[REFERRAL_NO] = @ReferralNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 8
        UPDATE t
           SET t.[REMARKS] = t.[REMARKS]
          FROM dbo.EMEA_MARINE_REFERRAL AS t
         WHERE t.[REFERRAL_NO] = @ReferralNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 9
        UPDATE t
           SET t.[BROKER_REF] = t.[BROKER_REF]
          FROM dbo.EMEA_MARINE_REFERRAL AS t
         WHERE t.[REFERRAL_NO] = @ReferralNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 10
        UPDATE t
           SET t.[QUANTITY] = t.[QUANTITY] + 1
          FROM dbo.EMEA_MARINE_REFERRAL AS t
         WHERE t.[REFERRAL_NO] = @ReferralNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 11
        UPDATE t
           SET t.[CANCELLED_FLAG] = 1
          FROM dbo.EMEA_MARINE_REFERRAL AS t
         WHERE t.[REFERRAL_NO] = @ReferralNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        INSERT INTO dbo.AUDIT_LOG (TABLE_NAME, KEY_VALUE, USER_ID, LOGGED_AT)
        VALUES (N'EMEA_MARINE_REFERRAL', @ReferralNo, @UserId, SYSUTCDATETIME());
        COMMIT TRANSACTION;
    END TRY
    BEGIN CATCH
        IF @@TRANCOUNT > 0 ROLLBACK TRANSACTION;
        THROW;
    END CATCH
END
GO
