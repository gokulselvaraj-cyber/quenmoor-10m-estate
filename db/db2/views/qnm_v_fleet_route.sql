-- View QNM.V_FLEET_ROUTE: read-only projection of fleet route for the portal and reporting
CREATE VIEW QNM.V_FLEET_ROUTE AS
  SELECT t.ROUTE_NO,
         t.FLEET_REF,
         t.QUANTITY,
         t.TREATY_REF,
         t.BROKER_REF,
         t.DEDUCTIBLE_AMOUNT,
         t.SUM_INSURED,
         t.CONTACT_EMAIL,
         CASE WHEN t.STATUS_CODE = 'C' THEN 'CLOSED' ELSE 'OPEN' END AS STATE_TEXT
    FROM QNM.FLEET_ROUTE t
   WHERE t.ROUTE_NO IS NOT NULL
;

GRANT SELECT ON QNM.V_FLEET_ROUTE TO QNMREAD;
