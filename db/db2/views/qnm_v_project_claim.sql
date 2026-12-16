-- View QNM.V_PROJECT_CLAIM: read-only projection of project claim for the portal and reporting
CREATE VIEW QNM.V_PROJECT_CLAIM AS
  SELECT t.CLAIM_NO,
         t.PROJECT_REF,
         t.BROKER_REF,
         t.VESSEL_NAME,
         t.UPDATED_TS,
         t.EFFECTIVE_DATE,
         t.GROSS_WEIGHT_KG,
         t.STATUS_CODE,
         CASE WHEN t.STATUS_CODE = 'C' THEN 'CLOSED' ELSE 'OPEN' END AS STATE_TEXT
    FROM QNM.PROJECT_CLAIM t
   WHERE t.CANCELLED_FLAG <> 'Y'
;

GRANT SELECT ON QNM.V_PROJECT_CLAIM TO QNMREAD;
