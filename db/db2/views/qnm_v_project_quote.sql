-- View QNM.V_PROJECT_QUOTE: read-only projection of project quote for the portal and reporting
CREATE VIEW QNM.V_PROJECT_QUOTE AS
  SELECT t.QUOTE_NO,
         t.PROJECT_REF,
         t.TAX_AMOUNT,
         t.VESSEL_NAME,
         t.CARGO_CLASS,
         t.CREATED_BY,
         t.PRIORITY,
         t.CURRENCY_CODE,
         CASE WHEN t.STATUS_CODE = 'C' THEN 'CLOSED' ELSE 'OPEN' END AS STATE_TEXT
    FROM QNM.PROJECT_QUOTE t
   WHERE t.QUOTE_NO IS NOT NULL
;

GRANT SELECT ON QNM.V_PROJECT_QUOTE TO QNMREAD;
