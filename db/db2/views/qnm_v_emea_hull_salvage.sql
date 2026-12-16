-- View QNM.V_EMEA_HULL_SALVAGE: read-only projection of emea hull salvage for the portal and reporting
CREATE VIEW QNM.V_EMEA_HULL_SALVAGE AS
  SELECT t.SALVAGE_NO,
         t.HULL_REF,
         t.PERIL_CODE,
         t.EXPIRY_DATE,
         t.PRIORITY,
         t.LINE_COUNT,
         t.UPDATED_TS,
         t.RATE_PCT,
         CASE WHEN t.STATUS_CODE = 'C' THEN 'CLOSED' ELSE 'OPEN' END AS STATE_TEXT
    FROM QNM.EMEA_HULL_SALVAGE t
   WHERE t.SALVAGE_NO IS NOT NULL
;

GRANT SELECT ON QNM.V_EMEA_HULL_SALVAGE TO QNMREAD;
