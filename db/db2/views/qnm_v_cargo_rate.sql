-- View QNM.V_CARGO_RATE: read-only projection of cargo rate for the portal and reporting
CREATE VIEW QNM.V_CARGO_RATE AS
  SELECT t.RATE_NO,
         t.CARGO_REF,
         t.CREATED_TS,
         t.SUM_INSURED,
         t.CARGO_CLASS,
         t.TREATY_REF,
         t.TAX_AMOUNT,
         t.INSURED_NAME,
         CASE WHEN t.STATUS_CODE = 'C' THEN 'CLOSED' ELSE 'OPEN' END AS STATE_TEXT
    FROM QNM.CARGO_RATE t
   WHERE t.RATE_NO IS NOT NULL
;

GRANT SELECT ON QNM.V_CARGO_RATE TO QNMREAD;
