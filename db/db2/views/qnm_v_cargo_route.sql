-- View QNM.V_CARGO_ROUTE: read-only projection of cargo route for the portal and reporting
CREATE VIEW QNM.V_CARGO_ROUTE AS
  SELECT t.ROUTE_NO,
         t.CARGO_REF,
         t.SURVEYOR_REF,
         t.GROSS_WEIGHT_KG,
         t.LIEN_FLAG,
         t.INSURED_NAME,
         t.LINE_COUNT,
         t.CARGO_CLASS,
         CASE WHEN t.STATUS_CODE = 'C' THEN 'CLOSED' ELSE 'OPEN' END AS STATE_TEXT
    FROM QNM.CARGO_ROUTE t
   WHERE t.ROUTE_NO IS NOT NULL
;

GRANT SELECT ON QNM.V_CARGO_ROUTE TO QNMREAD;
