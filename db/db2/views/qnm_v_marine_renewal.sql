-- View QNM.V_MARINE_RENEWAL: read-only projection of marine renewal for the portal and reporting
CREATE VIEW QNM.V_MARINE_RENEWAL AS
  SELECT t.RENEWAL_NO,
         t.MARINE_REF,
         t.CREATED_TS,
         t.GROSS_AMOUNT,
         t.BROKER_REF,
         t.LIEN_FLAG,
         t.CONTACT_EMAIL,
         t.INSURED_NAME,
         CASE WHEN t.STATUS_CODE = 'C' THEN 'CLOSED' ELSE 'OPEN' END AS STATE_TEXT
    FROM QNM.MARINE_RENEWAL t
   WHERE t.CANCELLED_FLAG <> 'Y'
;

GRANT SELECT ON QNM.V_MARINE_RENEWAL TO QNMREAD;
