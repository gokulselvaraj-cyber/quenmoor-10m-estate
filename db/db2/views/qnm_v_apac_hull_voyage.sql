-- View QNM.V_APAC_HULL_VOYAGE: read-only projection of apac hull voyage for the portal and reporting
CREATE VIEW QNM.V_APAC_HULL_VOYAGE AS
  SELECT t.VOYAGE_NO,
         t.HULL_REF,
         t.NET_AMOUNT,
         t.STATUS_CODE,
         t.UPDATED_TS,
         t.LINE_COUNT,
         t.CONTAINER_COUNT,
         t.EXPIRY_DATE,
         CASE WHEN t.STATUS_CODE = 'C' THEN 'CLOSED' ELSE 'OPEN' END AS STATE_TEXT
    FROM QNM.APAC_HULL_VOYAGE t
   WHERE t.VOYAGE_NO IS NOT NULL
;

GRANT SELECT ON QNM.V_APAC_HULL_VOYAGE TO QNMREAD;
