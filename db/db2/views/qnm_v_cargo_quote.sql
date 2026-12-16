-- View QNM.V_CARGO_QUOTE: read-only projection of cargo quote for the portal and reporting
CREATE VIEW QNM.V_CARGO_QUOTE AS
  SELECT t.QUOTE_NO,
         t.CARGO_REF,
         t.COUNTRY_CODE,
         t.GROSS_WEIGHT_KG,
         t.CONTAINER_COUNT,
         t.EFFECTIVE_DATE,
         t.EXPIRY_DATE,
         t.TAX_AMOUNT,
         CASE WHEN t.STATUS_CODE = 'C' THEN 'CLOSED' ELSE 'OPEN' END AS STATE_TEXT
    FROM QNM.CARGO_QUOTE t
   WHERE t.QUOTE_NO IS NOT NULL
;

GRANT SELECT ON QNM.V_CARGO_QUOTE TO QNMREAD;
