-- View QNM.V_EMEA_HULL_ROUTE: read-only projection of emea hull route for the portal and reporting
CREATE VIEW QNM.V_EMEA_HULL_ROUTE AS
  SELECT t.ROUTE_NO,
         t.HULL_REF,
         t.GROSS_AMOUNT,
         t.CONTAINER_COUNT,
         t.REMARKS,
         t.COUNTRY_CODE,
         t.INSURED_NAME,
         t.RATE_PCT,
         CASE WHEN t.STATUS_CODE = 'C' THEN 'CLOSED' ELSE 'OPEN' END AS STATE_TEXT
    FROM QNM.EMEA_HULL_ROUTE t
   WHERE t.ROUTE_NO IS NOT NULL
;

GRANT SELECT ON QNM.V_EMEA_HULL_ROUTE TO QNMREAD;
