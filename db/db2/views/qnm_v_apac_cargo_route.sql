-- View QNM.V_APAC_CARGO_ROUTE: read-only projection of apac cargo route for the portal and reporting
CREATE VIEW QNM.V_APAC_CARGO_ROUTE AS
  SELECT t.ROUTE_NO,
         t.CARGO_REF,
         t.GROSS_AMOUNT,
         t.QUANTITY,
         t.PRIORITY,
         t.APPROVED_FLAG,
         t.SUM_INSURED,
         t.RATE_PCT,
         CASE WHEN t.STATUS_CODE = 'C' THEN 'CLOSED' ELSE 'OPEN' END AS STATE_TEXT
    FROM QNM.APAC_CARGO_ROUTE t
   WHERE t.ROUTE_NO IS NOT NULL
;

GRANT SELECT ON QNM.V_APAC_CARGO_ROUTE TO QNMREAD;
