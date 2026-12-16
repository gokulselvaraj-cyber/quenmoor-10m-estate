-- View QNM.V_EMEA_BROKER_HOLD: read-only projection of emea broker hold for the portal and reporting
CREATE VIEW QNM.V_EMEA_BROKER_HOLD AS
  SELECT t.HOLD_NO,
         t.BROKER_REF,
         t.TAX_AMOUNT,
         t.EXPIRY_DATE,
         t.LIEN_FLAG,
         t.DEDUCTIBLE_AMOUNT,
         t.CANCELLED_FLAG,
         t.STATUS_CODE,
         CASE WHEN t.STATUS_CODE = 'C' THEN 'CLOSED' ELSE 'OPEN' END AS STATE_TEXT
    FROM QNM.EMEA_BROKER_HOLD t
   WHERE t.CANCELLED_FLAG <> 'Y'
;

GRANT SELECT ON QNM.V_EMEA_BROKER_HOLD TO QNMREAD;
