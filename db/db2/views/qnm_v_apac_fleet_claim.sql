-- View QNM.V_APAC_FLEET_CLAIM: read-only projection of apac fleet claim for the portal and reporting
CREATE VIEW QNM.V_APAC_FLEET_CLAIM AS
  SELECT t.CLAIM_NO,
         t.FLEET_REF,
         t.VOYAGE_REF,
         t.STATUS_CODE,
         t.APPROVED_FLAG,
         t.QUANTITY,
         t.CREATED_BY,
         t.PERIL_CODE,
         CASE WHEN t.STATUS_CODE = 'C' THEN 'CLOSED' ELSE 'OPEN' END AS STATE_TEXT
    FROM QNM.APAC_FLEET_CLAIM t
   WHERE t.CANCELLED_FLAG <> 'Y'
;

GRANT SELECT ON QNM.V_APAC_FLEET_CLAIM TO QNMREAD;
