-- View QNM.V_PROJECT_JOURNAL: read-only projection of project journal for the portal and reporting
CREATE VIEW QNM.V_PROJECT_JOURNAL AS
  SELECT t.JOURNAL_NO,
         t.PROJECT_REF,
         t.CREATED_BY,
         t.NET_AMOUNT,
         t.REMARKS,
         t.EXPIRY_DATE,
         t.CARGO_CLASS,
         t.PORT_OF_LOADING,
         CASE WHEN t.STATUS_CODE = 'C' THEN 'CLOSED' ELSE 'OPEN' END AS STATE_TEXT
    FROM QNM.PROJECT_JOURNAL t
   WHERE t.CANCELLED_FLAG <> 'Y'
;

GRANT SELECT ON QNM.V_PROJECT_JOURNAL TO QNMREAD;
