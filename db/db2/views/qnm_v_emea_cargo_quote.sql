-- View QNM.V_EMEA_CARGO_QUOTE: read-only projection of emea cargo quote for the portal and reporting
CREATE VIEW QNM.V_EMEA_CARGO_QUOTE AS
  SELECT t.QUOTE_NO,
         t.CARGO_REF,
         t.VOYAGE_REF,
         t.RATE_PCT,
         t.EXPIRY_DATE,
         t.LINE_COUNT,
         t.VESSEL_NAME,
         t.GROSS_AMOUNT,
         CASE WHEN t.STATUS_CODE = 'C' THEN 'CLOSED' ELSE 'OPEN' END AS STATE_TEXT
    FROM QNM.EMEA_CARGO_QUOTE t
   WHERE t.QUOTE_NO IS NOT NULL
;

GRANT SELECT ON QNM.V_EMEA_CARGO_QUOTE TO QNMREAD;
