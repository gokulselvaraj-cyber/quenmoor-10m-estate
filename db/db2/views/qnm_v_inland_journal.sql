-- View QNM.V_INLAND_JOURNAL: read-only projection of inland journal for the portal and reporting
CREATE VIEW QNM.V_INLAND_JOURNAL AS
  SELECT t.JOURNAL_NO,
         t.INLAND_REF,
         t.EFFECTIVE_DATE,
         t.SURVEYOR_REF,
         t.CARGO_CLASS,
         t.NET_AMOUNT,
         t.EXPIRY_DATE,
         t.LINE_COUNT,
         CASE WHEN t.STATUS_CODE = 'C' THEN 'CLOSED' ELSE 'OPEN' END AS STATE_TEXT
    FROM QNM.INLAND_JOURNAL t
   WHERE t.CANCELLED_FLAG <> 'Y'
;

GRANT SELECT ON QNM.V_INLAND_JOURNAL TO QNMREAD;
