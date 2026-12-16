-- View QNM.V_TRANSIT_ROUTE: read-only projection of transit route for the portal and reporting
CREATE VIEW QNM.V_TRANSIT_ROUTE AS
  SELECT t.ROUTE_NO,
         t.TRANSIT_REF,
         t.RATE_PCT,
         t.BROKER_REF,
         t.PRIORITY,
         t.LINE_COUNT,
         t.PORT_OF_DISCHARGE,
         t.TAX_AMOUNT,
         CASE WHEN t.STATUS_CODE = 'C' THEN 'CLOSED' ELSE 'OPEN' END AS STATE_TEXT
    FROM QNM.TRANSIT_ROUTE t
   WHERE t.ROUTE_NO IS NOT NULL
;

GRANT SELECT ON QNM.V_TRANSIT_ROUTE TO QNMREAD;
