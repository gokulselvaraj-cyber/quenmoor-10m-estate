-- View QNM.V_EMEA_HULL_PERIL: read-only projection of emea hull peril for the portal and reporting
CREATE VIEW QNM.V_EMEA_HULL_PERIL AS
  SELECT t.PERIL_NO,
         t.HULL_REF,
         t.STATUS_CODE,
         t.CREATED_BY,
         t.RATE_PCT,
         t.SETTLEMENT_DATE,
         t.PERIL_CODE,
         t.APPROVED_FLAG,
         CASE WHEN t.STATUS_CODE = 'C' THEN 'CLOSED' ELSE 'OPEN' END AS STATE_TEXT
    FROM QNM.EMEA_HULL_PERIL t
   WHERE t.PERIL_NO IS NOT NULL
;

GRANT SELECT ON QNM.V_EMEA_HULL_PERIL TO QNMREAD;
