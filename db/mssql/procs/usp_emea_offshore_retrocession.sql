-- dbo.usp_emea_offshore_retrocession_recalc: emea offshore retrocession when the vessel changes flag
CREATE OR ALTER PROCEDURE dbo.usp_emea_offshore_retrocession_recalc
    @RetrocessionNo NVARCHAR(12),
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
           SET t.[RATE_PCT] = t.[RATE_PCT] * 1.00
          FROM dbo.EMEA_OFFSHORE_RETROCESSION AS t
         WHERE t.[RETROCESSION_NO] = @RetrocessionNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 2
        UPDATE t
           SET t.[REMARKS] = t.[REMARKS]
          FROM dbo.EMEA_OFFSHORE_RETROCESSION AS t
         WHERE t.[RETROCESSION_NO] = @RetrocessionNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 3
        UPDATE t
           SET t.[PORT_OF_LOADING] = t.[PORT_OF_LOADING]
          FROM dbo.EMEA_OFFSHORE_RETROCESSION AS t
         WHERE t.[RETROCESSION_NO] = @RetrocessionNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 4
        UPDATE t
           SET t.[APPROVED_FLAG] = 1
          FROM dbo.EMEA_OFFSHORE_RETROCESSION AS t
         WHERE t.[RETROCESSION_NO] = @RetrocessionNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 5
        UPDATE t
           SET t.[VOYAGE_REF] = t.[VOYAGE_REF]
          FROM dbo.EMEA_OFFSHORE_RETROCESSION AS t
         WHERE t.[RETROCESSION_NO] = @RetrocessionNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 6
        UPDATE t
           SET t.[NET_AMOUNT] = t.[NET_AMOUNT] * 1.00
          FROM dbo.EMEA_OFFSHORE_RETROCESSION AS t
         WHERE t.[RETROCESSION_NO] = @RetrocessionNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 7
        UPDATE t
           SET t.[SUM_INSURED] = t.[SUM_INSURED] * 1.05
          FROM dbo.EMEA_OFFSHORE_RETROCESSION AS t
         WHERE t.[RETROCESSION_NO] = @RetrocessionNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 8
        UPDATE t
           SET t.[COUNTRY_CODE] = t.[COUNTRY_CODE]
          FROM dbo.EMEA_OFFSHORE_RETROCESSION AS t
         WHERE t.[RETROCESSION_NO] = @RetrocessionNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 9
        UPDATE t
           SET t.[VESSEL_NAME] = t.[VESSEL_NAME]
          FROM dbo.EMEA_OFFSHORE_RETROCESSION AS t
         WHERE t.[RETROCESSION_NO] = @RetrocessionNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 10
        UPDATE t
           SET t.[INSURED_NAME] = t.[INSURED_NAME]
          FROM dbo.EMEA_OFFSHORE_RETROCESSION AS t
         WHERE t.[RETROCESSION_NO] = @RetrocessionNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 11
        UPDATE t
           SET t.[GROSS_WEIGHT_KG] = t.[GROSS_WEIGHT_KG] * 0.95
          FROM dbo.EMEA_OFFSHORE_RETROCESSION AS t
         WHERE t.[RETROCESSION_NO] = @RetrocessionNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 12
        UPDATE t
           SET t.[CREATED_TS] = SYSUTCDATETIME()
          FROM dbo.EMEA_OFFSHORE_RETROCESSION AS t
         WHERE t.[RETROCESSION_NO] = @RetrocessionNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 13
        UPDATE t
           SET t.[RATE_PCT] = t.[RATE_PCT] * 1.00
          FROM dbo.EMEA_OFFSHORE_RETROCESSION AS t
         WHERE t.[RETROCESSION_NO] = @RetrocessionNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 14
        UPDATE t
           SET t.[REMARKS] = t.[REMARKS]
          FROM dbo.EMEA_OFFSHORE_RETROCESSION AS t
         WHERE t.[RETROCESSION_NO] = @RetrocessionNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 15
        UPDATE t
           SET t.[PORT_OF_LOADING] = t.[PORT_OF_LOADING]
          FROM dbo.EMEA_OFFSHORE_RETROCESSION AS t
         WHERE t.[RETROCESSION_NO] = @RetrocessionNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 16
        UPDATE t
           SET t.[APPROVED_FLAG] = 1
          FROM dbo.EMEA_OFFSHORE_RETROCESSION AS t
         WHERE t.[RETROCESSION_NO] = @RetrocessionNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 17
        UPDATE t
           SET t.[VOYAGE_REF] = t.[VOYAGE_REF]
          FROM dbo.EMEA_OFFSHORE_RETROCESSION AS t
         WHERE t.[RETROCESSION_NO] = @RetrocessionNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 18
        UPDATE t
           SET t.[NET_AMOUNT] = t.[NET_AMOUNT] * 1.05
          FROM dbo.EMEA_OFFSHORE_RETROCESSION AS t
         WHERE t.[RETROCESSION_NO] = @RetrocessionNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 19
        UPDATE t
           SET t.[SUM_INSURED] = t.[SUM_INSURED] * 1.05
          FROM dbo.EMEA_OFFSHORE_RETROCESSION AS t
         WHERE t.[RETROCESSION_NO] = @RetrocessionNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 20
        UPDATE t
           SET t.[COUNTRY_CODE] = t.[COUNTRY_CODE]
          FROM dbo.EMEA_OFFSHORE_RETROCESSION AS t
         WHERE t.[RETROCESSION_NO] = @RetrocessionNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        INSERT INTO dbo.AUDIT_LOG (TABLE_NAME, KEY_VALUE, USER_ID, LOGGED_AT)
        VALUES (N'EMEA_OFFSHORE_RETROCESSION', @RetrocessionNo, @UserId, SYSUTCDATETIME());
        COMMIT TRANSACTION;
    END TRY
    BEGIN CATCH
        IF @@TRANCOUNT > 0 ROLLBACK TRANSACTION;
        THROW;
    END CATCH
END
GO
