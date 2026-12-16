-- View QNM.V_CARGO_LEDGER: read-only projection of cargo ledger for the portal and reporting
CREATE VIEW QNM.V_CARGO_LEDGER AS
  SELECT t.LEDGER_NO,
         t.CARGO_REF,
         t.REMARKS,
         t.CREATED_TS,
         t.PORT_OF_DISCHARGE,
         t.STATUS_CODE,
         t.LINE_COUNT,
         t.CARGO_CLASS,
         CASE WHEN t.STATUS_CODE = 'C' THEN 'CLOSED' ELSE 'OPEN' END AS STATE_TEXT
    FROM QNM.CARGO_LEDGER t
   WHERE t.LEDGER_NO IS NOT NULL
;

GRANT SELECT ON QNM.V_CARGO_LEDGER TO QNMREAD;
