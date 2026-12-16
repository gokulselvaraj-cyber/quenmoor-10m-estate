-- View QNM.V_HULL_ROUTE: read-only projection of hull route for the portal and reporting
CREATE VIEW QNM.V_HULL_ROUTE AS
  SELECT t.ROUTE_NO,
         t.HULL_REF,
         t.CURRENCY_CODE,
         t.GROSS_AMOUNT,
         t.PRIORITY,
         t.EFFECTIVE_DATE,
         t.SETTLEMENT_DATE,
         t.SUM_INSURED,
         CASE WHEN t.STATUS_CODE = 'C' THEN 'CLOSED' ELSE 'OPEN' END AS STATE_TEXT
    FROM QNM.HULL_ROUTE t
   WHERE t.ROUTE_NO IS NOT NULL
;

GRANT SELECT ON QNM.V_HULL_ROUTE TO QNMREAD;
