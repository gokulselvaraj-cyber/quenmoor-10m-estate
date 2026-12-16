-- View QNM.V_PROJECT_LEDGER: read-only projection of project ledger for the portal and reporting
CREATE VIEW QNM.V_PROJECT_LEDGER AS
  SELECT t.LEDGER_NO,
         t.PROJECT_REF,
         t.CURRENCY_CODE,
         t.CARGO_CLASS,
         t.EFFECTIVE_DATE,
         t.LINE_COUNT,
         t.SUM_INSURED,
         t.REMARKS,
         CASE WHEN t.STATUS_CODE = 'C' THEN 'CLOSED' ELSE 'OPEN' END AS STATE_TEXT
    FROM QNM.PROJECT_LEDGER t
   WHERE t.CANCELLED_FLAG <> 'Y'
;

GRANT SELECT ON QNM.V_PROJECT_LEDGER TO QNMREAD;
