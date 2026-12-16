-- View QNM.V_TRANSIT_RATE: read-only projection of transit rate for the portal and reporting
CREATE VIEW QNM.V_TRANSIT_RATE AS
  SELECT t.RATE_NO,
         t.TRANSIT_REF,
         t.TAX_AMOUNT,
         t.RESERVE_AMOUNT,
         t.SUM_INSURED,
         t.SETTLEMENT_DATE,
         t.COUNTRY_CODE,
         t.LINE_COUNT,
         CASE WHEN t.STATUS_CODE = 'C' THEN 'CLOSED' ELSE 'OPEN' END AS STATE_TEXT
    FROM QNM.TRANSIT_RATE t
   WHERE t.RATE_NO IS NOT NULL
;

GRANT SELECT ON QNM.V_TRANSIT_RATE TO QNMREAD;
