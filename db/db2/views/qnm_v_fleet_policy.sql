-- View QNM.V_FLEET_POLICY: read-only projection of fleet policy for the portal and reporting
CREATE VIEW QNM.V_FLEET_POLICY AS
  SELECT t.POLICY_NO,
         t.FLEET_REF,
         t.REMARKS,
         t.APPROVED_FLAG,
         t.COUNTRY_CODE,
         t.VESSEL_NAME,
         t.GROSS_AMOUNT,
         t.CREATED_TS,
         CASE WHEN t.STATUS_CODE = 'C' THEN 'CLOSED' ELSE 'OPEN' END AS STATE_TEXT
    FROM QNM.FLEET_POLICY t
   WHERE t.POLICY_NO IS NOT NULL
;

GRANT SELECT ON QNM.V_FLEET_POLICY TO QNMREAD;
