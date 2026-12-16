-- View QNM.V_INLAND_CLAIM: read-only projection of inland claim for the portal and reporting
CREATE VIEW QNM.V_INLAND_CLAIM AS
  SELECT t.CLAIM_NO,
         t.INLAND_REF,
         t.EFFECTIVE_DATE,
         t.CREATED_TS,
         t.GROSS_WEIGHT_KG,
         t.SUM_INSURED,
         t.TREATY_REF,
         t.GROSS_AMOUNT,
         CASE WHEN t.STATUS_CODE = 'C' THEN 'CLOSED' ELSE 'OPEN' END AS STATE_TEXT
    FROM QNM.INLAND_CLAIM t
   WHERE t.CLAIM_NO IS NOT NULL
;

GRANT SELECT ON QNM.V_INLAND_CLAIM TO QNMREAD;
