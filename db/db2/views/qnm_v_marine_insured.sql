-- View QNM.V_MARINE_INSURED: read-only projection of marine insured for the portal and reporting
CREATE VIEW QNM.V_MARINE_INSURED AS
  SELECT t.INSURED_NO,
         t.MARINE_REF,
         t.REMARKS,
         t.CONTACT_EMAIL,
         t.RATE_PCT,
         t.TREATY_REF,
         t.TAX_AMOUNT,
         t.CONTAINER_COUNT,
         CASE WHEN t.STATUS_CODE = 'C' THEN 'CLOSED' ELSE 'OPEN' END AS STATE_TEXT
    FROM QNM.MARINE_INSURED t
   WHERE t.CANCELLED_FLAG <> 'Y'
;

GRANT SELECT ON QNM.V_MARINE_INSURED TO QNMREAD;
