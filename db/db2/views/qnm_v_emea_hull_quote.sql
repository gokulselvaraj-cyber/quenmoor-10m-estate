-- View QNM.V_EMEA_HULL_QUOTE: read-only projection of emea hull quote for the portal and reporting
CREATE VIEW QNM.V_EMEA_HULL_QUOTE AS
  SELECT t.QUOTE_NO,
         t.HULL_REF,
         t.TREATY_REF,
         t.EFFECTIVE_DATE,
         t.EXPIRY_DATE,
         t.CARGO_CLASS,
         t.PRIORITY,
         t.REMARKS,
         CASE WHEN t.STATUS_CODE = 'C' THEN 'CLOSED' ELSE 'OPEN' END AS STATE_TEXT
    FROM QNM.EMEA_HULL_QUOTE t
   WHERE t.QUOTE_NO IS NOT NULL
;

GRANT SELECT ON QNM.V_EMEA_HULL_QUOTE TO QNMREAD;
