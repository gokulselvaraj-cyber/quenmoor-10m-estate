-- View QNM.V_FLEET_CLAIM: read-only projection of fleet claim for the portal and reporting
CREATE VIEW QNM.V_FLEET_CLAIM AS
  SELECT t.CLAIM_NO,
         t.FLEET_REF,
         t.LINE_COUNT,
         t.VOYAGE_REF,
         t.CONTAINER_COUNT,
         t.RESERVE_AMOUNT,
         t.REMARKS,
         t.GROSS_WEIGHT_KG,
         CASE WHEN t.STATUS_CODE = 'C' THEN 'CLOSED' ELSE 'OPEN' END AS STATE_TEXT
    FROM QNM.FLEET_CLAIM t
   WHERE t.CLAIM_NO IS NOT NULL
;

GRANT SELECT ON QNM.V_FLEET_CLAIM TO QNMREAD;
