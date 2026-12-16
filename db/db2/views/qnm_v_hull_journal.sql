-- View QNM.V_HULL_JOURNAL: read-only projection of hull journal for the portal and reporting
CREATE VIEW QNM.V_HULL_JOURNAL AS
  SELECT t.JOURNAL_NO,
         t.HULL_REF,
         t.TREATY_REF,
         t.SUM_INSURED,
         t.RESERVE_AMOUNT,
         t.CREATED_BY,
         t.BROKER_REF,
         t.CARGO_CLASS,
         CASE WHEN t.STATUS_CODE = 'C' THEN 'CLOSED' ELSE 'OPEN' END AS STATE_TEXT
    FROM QNM.HULL_JOURNAL t
   WHERE t.JOURNAL_NO IS NOT NULL
;

GRANT SELECT ON QNM.V_HULL_JOURNAL TO QNMREAD;
