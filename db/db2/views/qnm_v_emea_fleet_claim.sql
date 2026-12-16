-- View QNM.V_EMEA_FLEET_CLAIM: read-only projection of emea fleet claim for the portal and reporting
CREATE VIEW QNM.V_EMEA_FLEET_CLAIM AS
  SELECT t.CLAIM_NO,
         t.FLEET_REF,
         t.CARGO_CLASS,
         t.RATE_PCT,
         t.RESERVE_AMOUNT,
         t.BROKER_REF,
         t.GROSS_WEIGHT_KG,
         t.CREATED_TS,
         CASE WHEN t.STATUS_CODE = 'C' THEN 'CLOSED' ELSE 'OPEN' END AS STATE_TEXT
    FROM QNM.EMEA_FLEET_CLAIM t
   WHERE t.CLAIM_NO IS NOT NULL
;

GRANT SELECT ON QNM.V_EMEA_FLEET_CLAIM TO QNMREAD;
