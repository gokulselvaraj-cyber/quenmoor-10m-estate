-- View QNM.V_PROJECT_LIMIT: read-only projection of project limit for the portal and reporting
CREATE VIEW QNM.V_PROJECT_LIMIT AS
  SELECT t.LIMIT_NO,
         t.PROJECT_REF,
         t.LINE_COUNT,
         t.PRIORITY,
         t.CANCELLED_FLAG,
         t.SURVEYOR_REF,
         t.VOYAGE_REF,
         t.NET_AMOUNT,
         CASE WHEN t.STATUS_CODE = 'C' THEN 'CLOSED' ELSE 'OPEN' END AS STATE_TEXT
    FROM QNM.PROJECT_LIMIT t
   WHERE t.CANCELLED_FLAG <> 'Y'
;

GRANT SELECT ON QNM.V_PROJECT_LIMIT TO QNMREAD;
