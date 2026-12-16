-- View QNM.V_EMEA_FLEET_ROUTE: read-only projection of emea fleet route for the portal and reporting
CREATE VIEW QNM.V_EMEA_FLEET_ROUTE AS
  SELECT t.ROUTE_NO,
         t.FLEET_REF,
         t.PERIL_CODE,
         t.CANCELLED_FLAG,
         t.TAX_AMOUNT,
         t.REMARKS,
         t.COUNTRY_CODE,
         t.BROKER_REF,
         CASE WHEN t.STATUS_CODE = 'C' THEN 'CLOSED' ELSE 'OPEN' END AS STATE_TEXT
    FROM QNM.EMEA_FLEET_ROUTE t
   WHERE t.CANCELLED_FLAG <> 'Y'
;

GRANT SELECT ON QNM.V_EMEA_FLEET_ROUTE TO QNMREAD;
