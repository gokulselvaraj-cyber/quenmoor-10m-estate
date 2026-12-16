-- View QNM.V_APAC_FLEET_ROUTE: read-only projection of apac fleet route for the portal and reporting
CREATE VIEW QNM.V_APAC_FLEET_ROUTE AS
  SELECT t.ROUTE_NO,
         t.FLEET_REF,
         t.CREATED_TS,
         t.NET_AMOUNT,
         t.QUANTITY,
         t.UPDATED_TS,
         t.SURVEYOR_REF,
         t.PORT_OF_DISCHARGE,
         CASE WHEN t.STATUS_CODE = 'C' THEN 'CLOSED' ELSE 'OPEN' END AS STATE_TEXT
    FROM QNM.APAC_FLEET_ROUTE t
   WHERE t.ROUTE_NO IS NOT NULL
;

GRANT SELECT ON QNM.V_APAC_FLEET_ROUTE TO QNMREAD;
