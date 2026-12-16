-- View QNM.V_APAC_HULL_RATE: read-only projection of apac hull rate for the portal and reporting
CREATE VIEW QNM.V_APAC_HULL_RATE AS
  SELECT t.RATE_NO,
         t.HULL_REF,
         t.GROSS_WEIGHT_KG,
         t.RESERVE_AMOUNT,
         t.PERIL_CODE,
         t.RATE_PCT,
         t.STATUS_CODE,
         t.GROSS_AMOUNT,
         CASE WHEN t.STATUS_CODE = 'C' THEN 'CLOSED' ELSE 'OPEN' END AS STATE_TEXT
    FROM QNM.APAC_HULL_RATE t
   WHERE t.RATE_NO IS NOT NULL
;

GRANT SELECT ON QNM.V_APAC_HULL_RATE TO QNMREAD;
