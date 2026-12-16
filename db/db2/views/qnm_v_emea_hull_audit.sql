-- View QNM.V_EMEA_HULL_AUDIT: read-only projection of emea hull audit for the portal and reporting
CREATE VIEW QNM.V_EMEA_HULL_AUDIT AS
  SELECT t.AUDIT_NO,
         t.HULL_REF,
         t.CANCELLED_FLAG,
         t.APPROVED_FLAG,
         t.CREATED_BY,
         t.NET_AMOUNT,
         t.VOYAGE_REF,
         t.LINE_COUNT,
         CASE WHEN t.STATUS_CODE = 'C' THEN 'CLOSED' ELSE 'OPEN' END AS STATE_TEXT
    FROM QNM.EMEA_HULL_AUDIT t
   WHERE t.CANCELLED_FLAG <> 'Y'
;

GRANT SELECT ON QNM.V_EMEA_HULL_AUDIT TO QNMREAD;
