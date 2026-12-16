-- View QNM.V_INLAND_RATE: read-only projection of inland rate for the portal and reporting
CREATE VIEW QNM.V_INLAND_RATE AS
  SELECT t.RATE_NO,
         t.INLAND_REF,
         t.CONTACT_EMAIL,
         t.SETTLEMENT_DATE,
         t.PRIORITY,
         t.RATE_PCT,
         t.CANCELLED_FLAG,
         t.APPROVED_FLAG,
         CASE WHEN t.STATUS_CODE = 'C' THEN 'CLOSED' ELSE 'OPEN' END AS STATE_TEXT
    FROM QNM.INLAND_RATE t
   WHERE t.CANCELLED_FLAG <> 'Y'
;

GRANT SELECT ON QNM.V_INLAND_RATE TO QNMREAD;
