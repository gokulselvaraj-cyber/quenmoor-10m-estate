-- View QNM.V_FLEET_REFERRAL: read-only projection of fleet referral for the portal and reporting
CREATE VIEW QNM.V_FLEET_REFERRAL AS
  SELECT t.REFERRAL_NO,
         t.FLEET_REF,
         t.COUNTRY_CODE,
         t.TREATY_REF,
         t.CANCELLED_FLAG,
         t.REMARKS,
         t.BROKER_REF,
         t.CONTACT_EMAIL,
         CASE WHEN t.STATUS_CODE = 'C' THEN 'CLOSED' ELSE 'OPEN' END AS STATE_TEXT
    FROM QNM.FLEET_REFERRAL t
   WHERE t.CANCELLED_FLAG <> 'Y'
;

GRANT SELECT ON QNM.V_FLEET_REFERRAL TO QNMREAD;
