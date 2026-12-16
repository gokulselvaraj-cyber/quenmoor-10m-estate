-- View QNM.V_BROKER_TREATY: read-only projection of broker treaty for the portal and reporting
CREATE VIEW QNM.V_BROKER_TREATY AS
  SELECT t.TREATY_NO,
         t.BROKER_REF,
         t.CREATED_BY,
         t.SURVEYOR_REF,
         t.CREATED_TS,
         t.LINE_COUNT,
         t.PRIORITY,
         t.LIEN_FLAG,
         CASE WHEN t.STATUS_CODE = 'C' THEN 'CLOSED' ELSE 'OPEN' END AS STATE_TEXT
    FROM QNM.BROKER_TREATY t
   WHERE t.CANCELLED_FLAG <> 'Y'
;

GRANT SELECT ON QNM.V_BROKER_TREATY TO QNMREAD;
