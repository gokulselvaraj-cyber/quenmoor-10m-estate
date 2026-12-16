-- View QNM.V_EMEA_MARINE_CESSION: read-only projection of emea marine cession for the portal and reporting
CREATE VIEW QNM.V_EMEA_MARINE_CESSION AS
  SELECT t.CESSION_NO,
         t.MARINE_REF,
         t.EXPIRY_DATE,
         t.RATE_PCT,
         t.TAX_AMOUNT,
         t.CREATED_BY,
         t.REMARKS,
         t.LINE_COUNT,
         CASE WHEN t.STATUS_CODE = 'C' THEN 'CLOSED' ELSE 'OPEN' END AS STATE_TEXT
    FROM QNM.EMEA_MARINE_CESSION t
   WHERE t.CANCELLED_FLAG <> 'Y'
;

GRANT SELECT ON QNM.V_EMEA_MARINE_CESSION TO QNMREAD;
