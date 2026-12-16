-- View QNM.V_APAC_HULL_ROUTE: read-only projection of apac hull route for the portal and reporting
CREATE VIEW QNM.V_APAC_HULL_ROUTE AS
  SELECT t.ROUTE_NO,
         t.HULL_REF,
         t.COUNTRY_CODE,
         t.TAX_AMOUNT,
         t.SURVEYOR_REF,
         t.GROSS_AMOUNT,
         t.UPDATED_TS,
         t.GROSS_WEIGHT_KG,
         CASE WHEN t.STATUS_CODE = 'C' THEN 'CLOSED' ELSE 'OPEN' END AS STATE_TEXT
    FROM QNM.APAC_HULL_ROUTE t
   WHERE t.ROUTE_NO IS NOT NULL
;

GRANT SELECT ON QNM.V_APAC_HULL_ROUTE TO QNMREAD;
