-- View QNM.V_APAC_FLEET_RATE: read-only projection of apac fleet rate for the portal and reporting
CREATE VIEW QNM.V_APAC_FLEET_RATE AS
  SELECT t.RATE_NO,
         t.FLEET_REF,
         t.QUANTITY,
         t.APPROVED_FLAG,
         t.SUM_INSURED,
         t.PERIL_CODE,
         t.UPDATED_TS,
         t.CREATED_TS,
         CASE WHEN t.STATUS_CODE = 'C' THEN 'CLOSED' ELSE 'OPEN' END AS STATE_TEXT
    FROM QNM.APAC_FLEET_RATE t
   WHERE t.RATE_NO IS NOT NULL
;

GRANT SELECT ON QNM.V_APAC_FLEET_RATE TO QNMREAD;
