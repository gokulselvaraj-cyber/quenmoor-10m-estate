-- View QNM.V_INLAND_ROUTE: read-only projection of inland route for the portal and reporting
CREATE VIEW QNM.V_INLAND_ROUTE AS
  SELECT t.ROUTE_NO,
         t.INLAND_REF,
         t.INSURED_NAME,
         t.GROSS_AMOUNT,
         t.REMARKS,
         t.SETTLEMENT_DATE,
         t.COUNTRY_CODE,
         t.BROKER_REF,
         CASE WHEN t.STATUS_CODE = 'C' THEN 'CLOSED' ELSE 'OPEN' END AS STATE_TEXT
    FROM QNM.INLAND_ROUTE t
   WHERE t.CANCELLED_FLAG <> 'Y'
;

GRANT SELECT ON QNM.V_INLAND_ROUTE TO QNMREAD;
