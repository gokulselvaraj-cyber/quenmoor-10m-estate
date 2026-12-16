-- View QNM.V_MARINE_VOYAGE: read-only projection of marine voyage for the portal and reporting
CREATE VIEW QNM.V_MARINE_VOYAGE AS
  SELECT t.VOYAGE_NO,
         t.MARINE_REF,
         t.LINE_COUNT,
         t.COUNTRY_CODE,
         t.PRIORITY,
         t.CARGO_CLASS,
         t.PERIL_CODE,
         t.TAX_AMOUNT,
         CASE WHEN t.STATUS_CODE = 'C' THEN 'CLOSED' ELSE 'OPEN' END AS STATE_TEXT
    FROM QNM.MARINE_VOYAGE t
   WHERE t.VOYAGE_NO IS NOT NULL
;

GRANT SELECT ON QNM.V_MARINE_VOYAGE TO QNMREAD;
