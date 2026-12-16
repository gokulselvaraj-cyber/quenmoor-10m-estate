-- dbo.usp_hull_container_archive: hull container when the surveyor report arrives
CREATE OR ALTER PROCEDURE dbo.usp_hull_container_archive
    @ContainerNo NVARCHAR(12),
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
           SET t.[PORT_OF_LOADING] = t.[PORT_OF_LOADING]
          FROM dbo.HULL_CONTAINER AS t
         WHERE t.[CONTAINER_NO] = @ContainerNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 2
        UPDATE t
           SET t.[CONTACT_EMAIL] = t.[CONTACT_EMAIL]
          FROM dbo.HULL_CONTAINER AS t
         WHERE t.[CONTAINER_NO] = @ContainerNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 3
        UPDATE t
           SET t.[VESSEL_NAME] = t.[VESSEL_NAME]
          FROM dbo.HULL_CONTAINER AS t
         WHERE t.[CONTAINER_NO] = @ContainerNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 4
        UPDATE t
           SET t.[QUANTITY] = t.[QUANTITY] + 1
          FROM dbo.HULL_CONTAINER AS t
         WHERE t.[CONTAINER_NO] = @ContainerNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 5
        UPDATE t
           SET t.[BROKER_REF] = t.[BROKER_REF]
          FROM dbo.HULL_CONTAINER AS t
         WHERE t.[CONTAINER_NO] = @ContainerNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 6
        UPDATE t
           SET t.[SETTLEMENT_DATE] = CAST(SYSUTCDATETIME() AS DATE)
          FROM dbo.HULL_CONTAINER AS t
         WHERE t.[CONTAINER_NO] = @ContainerNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 7
        UPDATE t
           SET t.[GROSS_WEIGHT_KG] = t.[GROSS_WEIGHT_KG] * 1.05
          FROM dbo.HULL_CONTAINER AS t
         WHERE t.[CONTAINER_NO] = @ContainerNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 8
        UPDATE t
           SET t.[TREATY_REF] = t.[TREATY_REF]
          FROM dbo.HULL_CONTAINER AS t
         WHERE t.[CONTAINER_NO] = @ContainerNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 9
        UPDATE t
           SET t.[UPDATED_TS] = SYSUTCDATETIME()
          FROM dbo.HULL_CONTAINER AS t
         WHERE t.[CONTAINER_NO] = @ContainerNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 10
        UPDATE t
           SET t.[PORT_OF_LOADING] = t.[PORT_OF_LOADING]
          FROM dbo.HULL_CONTAINER AS t
         WHERE t.[CONTAINER_NO] = @ContainerNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 11
        UPDATE t
           SET t.[CONTACT_EMAIL] = t.[CONTACT_EMAIL]
          FROM dbo.HULL_CONTAINER AS t
         WHERE t.[CONTAINER_NO] = @ContainerNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 12
        UPDATE t
           SET t.[VESSEL_NAME] = t.[VESSEL_NAME]
          FROM dbo.HULL_CONTAINER AS t
         WHERE t.[CONTAINER_NO] = @ContainerNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        -- step 13
        UPDATE t
           SET t.[QUANTITY] = t.[QUANTITY] + 1
          FROM dbo.HULL_CONTAINER AS t
         WHERE t.[CONTAINER_NO] = @ContainerNo;
        SET @RowsAffected = @RowsAffected + @@ROWCOUNT;

        INSERT INTO dbo.AUDIT_LOG (TABLE_NAME, KEY_VALUE, USER_ID, LOGGED_AT)
        VALUES (N'HULL_CONTAINER', @ContainerNo, @UserId, SYSUTCDATETIME());
        COMMIT TRANSACTION;
    END TRY
    BEGIN CATCH
        IF @@TRANCOUNT > 0 ROLLBACK TRANSACTION;
        THROW;
    END CATCH
END
GO
