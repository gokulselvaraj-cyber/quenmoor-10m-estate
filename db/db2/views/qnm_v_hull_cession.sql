-- View QNM.V_HULL_CESSION: read-only projection of hull cession for the portal and reporting
CREATE VIEW QNM.V_HULL_CESSION AS
  SELECT t.CESSION_NO,
         t.HULL_REF,
         t.REMARKS,
         t.PERIL_CODE,
         t.APPROVED_FLAG,
         t.TAX_AMOUNT,
         t.CANCELLED_FLAG,
         t.PRIORITY,
         CASE WHEN t.STATUS_CODE = 'C' THEN 'CLOSED' ELSE 'OPEN' END AS STATE_TEXT
    FROM QNM.HULL_CESSION t
   WHERE t.CANCELLED_FLAG <> 'Y'
;

GRANT SELECT ON QNM.V_HULL_CESSION TO QNMREAD;
