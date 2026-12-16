-- View QNM.V_HULL_CLAIM: read-only projection of hull claim for the portal and reporting
CREATE VIEW QNM.V_HULL_CLAIM AS
  SELECT t.CLAIM_NO,
         t.HULL_REF,
         t.PERIL_CODE,
         t.CONTACT_EMAIL,
         t.PRIORITY,
         t.LINE_COUNT,
         t.VOYAGE_REF,
         t.SURVEYOR_REF,
         CASE WHEN t.STATUS_CODE = 'C' THEN 'CLOSED' ELSE 'OPEN' END AS STATE_TEXT
    FROM QNM.HULL_CLAIM t
   WHERE t.CLAIM_NO IS NOT NULL
;

GRANT SELECT ON QNM.V_HULL_CLAIM TO QNMREAD;
