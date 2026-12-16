-- View QNM.V_CARGO_VOYAGE: read-only projection of cargo voyage for the portal and reporting
CREATE VIEW QNM.V_CARGO_VOYAGE AS
  SELECT t.VOYAGE_NO,
         t.CARGO_REF,
         t.CREATED_BY,
         t.APPROVED_FLAG,
         t.SUM_INSURED,
         t.LINE_COUNT,
         t.CREATED_TS,
         t.SETTLEMENT_DATE,
         CASE WHEN t.STATUS_CODE = 'C' THEN 'CLOSED' ELSE 'OPEN' END AS STATE_TEXT
    FROM QNM.CARGO_VOYAGE t
   WHERE t.VOYAGE_NO IS NOT NULL
;

GRANT SELECT ON QNM.V_CARGO_VOYAGE TO QNMREAD;
