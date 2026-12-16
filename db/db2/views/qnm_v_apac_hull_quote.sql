-- View QNM.V_APAC_HULL_QUOTE: read-only projection of apac hull quote for the portal and reporting
CREATE VIEW QNM.V_APAC_HULL_QUOTE AS
  SELECT t.QUOTE_NO,
         t.HULL_REF,
         t.SURVEYOR_REF,
         t.GROSS_WEIGHT_KG,
         t.CARGO_CLASS,
         t.CONTAINER_COUNT,
         t.CREATED_TS,
         t.LINE_COUNT,
         CASE WHEN t.STATUS_CODE = 'C' THEN 'CLOSED' ELSE 'OPEN' END AS STATE_TEXT
    FROM QNM.APAC_HULL_QUOTE t
   WHERE t.QUOTE_NO IS NOT NULL
;

GRANT SELECT ON QNM.V_APAC_HULL_QUOTE TO QNMREAD;
