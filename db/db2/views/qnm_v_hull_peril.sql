-- View QNM.V_HULL_PERIL: read-only projection of hull peril for the portal and reporting
CREATE VIEW QNM.V_HULL_PERIL AS
  SELECT t.PERIL_NO,
         t.HULL_REF,
         t.CONTAINER_COUNT,
         t.CREATED_TS,
         t.PRIORITY,
         t.QUANTITY,
         t.PERIL_CODE,
         t.VESSEL_NAME,
         CASE WHEN t.STATUS_CODE = 'C' THEN 'CLOSED' ELSE 'OPEN' END AS STATE_TEXT
    FROM QNM.HULL_PERIL t
   WHERE t.PERIL_NO IS NOT NULL
;

GRANT SELECT ON QNM.V_HULL_PERIL TO QNMREAD;
