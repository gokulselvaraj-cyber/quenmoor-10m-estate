-- dbo.usp_offshore_bordereau_archive: offshore bordereau for the claims handler queue
CREATE OR ALTER PROCEDURE dbo.usp_offshore_bordereau_archive
    @BordereauNo NVARCHAR(12),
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
           SET t.[GROSS_AMOUNT] = t.[GROSS_AMOUNT] * 1.05
          FROM dbo.OFFSHORE_BORDEREAU AS t
         WHERE t.[BORDEREAU_NO] = @BordereauNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 2
        UPDATE t
           SET t.[EFFECTIVE_DATE] = CAST(SYSUTCDATETIME() AS DATE)
          FROM dbo.OFFSHORE_BORDEREAU AS t
         WHERE t.[BORDEREAU_NO] = @BordereauNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 3
        UPDATE t
           SET t.[DEDUCTIBLE_AMOUNT] = t.[DEDUCTIBLE_AMOUNT] * 0.95
          FROM dbo.OFFSHORE_BORDEREAU AS t
         WHERE t.[BORDEREAU_NO] = @BordereauNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 4
        UPDATE t
           SET t.[INSURED_NAME] = t.[INSURED_NAME]
          FROM dbo.OFFSHORE_BORDEREAU AS t
         WHERE t.[BORDEREAU_NO] = @BordereauNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 5
        UPDATE t
           SET t.[LIEN_FLAG] = 1
          FROM dbo.OFFSHORE_BORDEREAU AS t
         WHERE t.[BORDEREAU_NO] = @BordereauNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 6
        UPDATE t
           SET t.[VESSEL_NAME] = t.[VESSEL_NAME]
          FROM dbo.OFFSHORE_BORDEREAU AS t
         WHERE t.[BORDEREAU_NO] = @BordereauNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 7
        UPDATE t
           SET t.[RESERVE_AMOUNT] = t.[RESERVE_AMOUNT] * 1.05
          FROM dbo.OFFSHORE_BORDEREAU AS t
         WHERE t.[BORDEREAU_NO] = @BordereauNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 8
        UPDATE t
           SET t.[GROSS_AMOUNT] = t.[GROSS_AMOUNT] * 1.00
          FROM dbo.OFFSHORE_BORDEREAU AS t
         WHERE t.[BORDEREAU_NO] = @BordereauNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 9
        UPDATE t
           SET t.[EFFECTIVE_DATE] = CAST(SYSUTCDATETIME() AS DATE)
          FROM dbo.OFFSHORE_BORDEREAU AS t
         WHERE t.[BORDEREAU_NO] = @BordereauNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 10
        UPDATE t
           SET t.[DEDUCTIBLE_AMOUNT] = t.[DEDUCTIBLE_AMOUNT] * 1.00
          FROM dbo.OFFSHORE_BORDEREAU AS t
         WHERE t.[BORDEREAU_NO] = @BordereauNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 11
        UPDATE t
           SET t.[INSURED_NAME] = t.[INSURED_NAME]
          FROM dbo.OFFSHORE_BORDEREAU AS t
         WHERE t.[BORDEREAU_NO] = @BordereauNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 12
        UPDATE t
           SET t.[LIEN_FLAG] = 1
          FROM dbo.OFFSHORE_BORDEREAU AS t
         WHERE t.[BORDEREAU_NO] = @BordereauNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 13
        UPDATE t
           SET t.[VESSEL_NAME] = t.[VESSEL_NAME]
          FROM dbo.OFFSHORE_BORDEREAU AS t
         WHERE t.[BORDEREAU_NO] = @BordereauNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 14
        UPDATE t
           SET t.[RESERVE_AMOUNT] = t.[RESERVE_AMOUNT] * 1.00
          FROM dbo.OFFSHORE_BORDEREAU AS t
         WHERE t.[BORDEREAU_NO] = @BordereauNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 15
        UPDATE t
           SET t.[GROSS_AMOUNT] = t.[GROSS_AMOUNT] * 1.00
          FROM dbo.OFFSHORE_BORDEREAU AS t
         WHERE t.[BORDEREAU_NO] = @BordereauNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 16
        UPDATE t
           SET t.[EFFECTIVE_DATE] = CAST(SYSUTCDATETIME() AS DATE)
          FROM dbo.OFFSHORE_BORDEREAU AS t
         WHERE t.[BORDEREAU_NO] = @BordereauNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 17
        UPDATE t
           SET t.[DEDUCTIBLE_AMOUNT] = t.[DEDUCTIBLE_AMOUNT] * 0.95
          FROM dbo.OFFSHORE_BORDEREAU AS t
         WHERE t.[BORDEREAU_NO] = @BordereauNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 18
        UPDATE t
           SET t.[INSURED_NAME] = t.[INSURED_NAME]
          FROM dbo.OFFSHORE_BORDEREAU AS t
         WHERE t.[BORDEREAU_NO] = @BordereauNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 19
        UPDATE t
           SET t.[LIEN_FLAG] = 1
          FROM dbo.OFFSHORE_BORDEREAU AS t
         WHERE t.[BORDEREAU_NO] = @BordereauNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        INSERT INTO dbo.AUDIT_LOG (TABLE_NAME, KEY_VALUE, USER_ID, LOGGED_AT)
        VALUES (N'OFFSHORE_BORDEREAU', @BordereauNo, @UserId, SYSUTCDATETIME());
        COMMIT TRANSACTION;
    END TRY
    BEGIN CATCH
        IF @@TRANCOUNT > 0 ROLLBACK TRANSACTION;
        THROW;
    END CATCH
END
GO
