-- View QNM.V_EMEA_BROKER_SLIP: read-only projection of emea broker slip for the portal and reporting
CREATE VIEW QNM.V_EMEA_BROKER_SLIP AS
  SELECT t.SLIP_NO,
         t.BROKER_REF,
         t.EXPIRY_DATE,
         t.PERIL_CODE,
         t.REMARKS,
         t.GROSS_WEIGHT_KG,
         t.SUM_INSURED,
         t.VESSEL_NAME,
         CASE WHEN t.STATUS_CODE = 'C' THEN 'CLOSED' ELSE 'OPEN' END AS STATE_TEXT
    FROM QNM.EMEA_BROKER_SLIP t
   WHERE t.CANCELLED_FLAG <> 'Y'
;

GRANT SELECT ON QNM.V_EMEA_BROKER_SLIP TO QNMREAD;
