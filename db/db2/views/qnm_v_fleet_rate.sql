-- View QNM.V_FLEET_RATE: read-only projection of fleet rate for the portal and reporting
CREATE VIEW QNM.V_FLEET_RATE AS
  SELECT t.RATE_NO,
         t.FLEET_REF,
         t.UPDATED_TS,
         t.INSURED_NAME,
         t.DEDUCTIBLE_AMOUNT,
         t.LINE_COUNT,
         t.TAX_AMOUNT,
         t.STATUS_CODE,
         CASE WHEN t.STATUS_CODE = 'C' THEN 'CLOSED' ELSE 'OPEN' END AS STATE_TEXT
    FROM QNM.FLEET_RATE t
   WHERE t.RATE_NO IS NOT NULL
;

GRANT SELECT ON QNM.V_FLEET_RATE TO QNMREAD;
