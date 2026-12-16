-- View QNM.V_CARGO_JOURNAL: read-only projection of cargo journal for the portal and reporting
CREATE VIEW QNM.V_CARGO_JOURNAL AS
  SELECT t.JOURNAL_NO,
         t.CARGO_REF,
         t.VESSEL_NAME,
         t.TREATY_REF,
         t.CANCELLED_FLAG,
         t.CARGO_CLASS,
         t.INSURED_NAME,
         t.NET_AMOUNT,
         CASE WHEN t.STATUS_CODE = 'C' THEN 'CLOSED' ELSE 'OPEN' END AS STATE_TEXT
    FROM QNM.CARGO_JOURNAL t
   WHERE t.CANCELLED_FLAG <> 'Y'
;

GRANT SELECT ON QNM.V_CARGO_JOURNAL TO QNMREAD;
