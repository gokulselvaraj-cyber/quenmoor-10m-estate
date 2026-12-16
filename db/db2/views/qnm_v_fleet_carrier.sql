-- View QNM.V_FLEET_CARRIER: read-only projection of fleet carrier for the portal and reporting
CREATE VIEW QNM.V_FLEET_CARRIER AS
  SELECT t.CARRIER_NO,
         t.FLEET_REF,
         t.SUM_INSURED,
         t.CONTACT_EMAIL,
         t.CANCELLED_FLAG,
         t.INSURED_NAME,
         t.APPROVED_FLAG,
         t.LIEN_FLAG,
         CASE WHEN t.STATUS_CODE = 'C' THEN 'CLOSED' ELSE 'OPEN' END AS STATE_TEXT
    FROM QNM.FLEET_CARRIER t
   WHERE t.CANCELLED_FLAG <> 'Y'
;

GRANT SELECT ON QNM.V_FLEET_CARRIER TO QNMREAD;
