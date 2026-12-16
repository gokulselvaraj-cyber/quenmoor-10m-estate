-- View QNM.V_FLEET_PREMIUM: read-only projection of fleet premium for the portal and reporting
CREATE VIEW QNM.V_FLEET_PREMIUM AS
  SELECT t.PREMIUM_NO,
         t.FLEET_REF,
         t.UPDATED_TS,
         t.REMARKS,
         t.TREATY_REF,
         t.PERIL_CODE,
         t.EXPIRY_DATE,
         t.VOYAGE_REF,
         CASE WHEN t.STATUS_CODE = 'C' THEN 'CLOSED' ELSE 'OPEN' END AS STATE_TEXT
    FROM QNM.FLEET_PREMIUM t
   WHERE t.PREMIUM_NO IS NOT NULL
;

GRANT SELECT ON QNM.V_FLEET_PREMIUM TO QNMREAD;
