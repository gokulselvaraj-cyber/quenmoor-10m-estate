-- View QNM.V_BROKER_CLAIM: read-only projection of broker claim for the portal and reporting
CREATE VIEW QNM.V_BROKER_CLAIM AS
  SELECT t.CLAIM_NO,
         t.BROKER_REF,
         t.STATUS_CODE,
         t.SUM_INSURED,
         t.GROSS_AMOUNT,
         t.VOYAGE_REF,
         t.PRIORITY,
         t.VESSEL_NAME,
         CASE WHEN t.STATUS_CODE = 'C' THEN 'CLOSED' ELSE 'OPEN' END AS STATE_TEXT
    FROM QNM.BROKER_CLAIM t
   WHERE t.CLAIM_NO IS NOT NULL
;

GRANT SELECT ON QNM.V_BROKER_CLAIM TO QNMREAD;
