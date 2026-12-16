-- View QNM.V_EMEA_BROKER_TREATY: read-only projection of emea broker treaty for the portal and reporting
CREATE VIEW QNM.V_EMEA_BROKER_TREATY AS
  SELECT t.TREATY_NO,
         t.BROKER_REF,
         t.LIEN_FLAG,
         t.TAX_AMOUNT,
         t.CREATED_TS,
         t.VESSEL_NAME,
         t.REMARKS,
         t.EFFECTIVE_DATE,
         CASE WHEN t.STATUS_CODE = 'C' THEN 'CLOSED' ELSE 'OPEN' END AS STATE_TEXT
    FROM QNM.EMEA_BROKER_TREATY t
   WHERE t.CANCELLED_FLAG <> 'Y'
;

GRANT SELECT ON QNM.V_EMEA_BROKER_TREATY TO QNMREAD;
