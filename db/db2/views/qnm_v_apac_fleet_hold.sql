-- View QNM.V_APAC_FLEET_HOLD: read-only projection of apac fleet hold for the portal and reporting
CREATE VIEW QNM.V_APAC_FLEET_HOLD AS
  SELECT t.HOLD_NO,
         t.FLEET_REF,
         t.INSURED_NAME,
         t.GROSS_AMOUNT,
         t.BROKER_REF,
         t.SURVEYOR_REF,
         t.VESSEL_NAME,
         t.UPDATED_TS,
         CASE WHEN t.STATUS_CODE = 'C' THEN 'CLOSED' ELSE 'OPEN' END AS STATE_TEXT
    FROM QNM.APAC_FLEET_HOLD t
   WHERE t.HOLD_NO IS NOT NULL
;

GRANT SELECT ON QNM.V_APAC_FLEET_HOLD TO QNMREAD;
