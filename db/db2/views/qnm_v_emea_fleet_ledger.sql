-- View QNM.V_EMEA_FLEET_LEDGER: read-only projection of emea fleet ledger for the portal and reporting
CREATE VIEW QNM.V_EMEA_FLEET_LEDGER AS
  SELECT t.LEDGER_NO,
         t.FLEET_REF,
         t.SUM_INSURED,
         t.VESSEL_NAME,
         t.GROSS_AMOUNT,
         t.UPDATED_TS,
         t.TAX_AMOUNT,
         t.CANCELLED_FLAG,
         CASE WHEN t.STATUS_CODE = 'C' THEN 'CLOSED' ELSE 'OPEN' END AS STATE_TEXT
    FROM QNM.EMEA_FLEET_LEDGER t
   WHERE t.CANCELLED_FLAG <> 'Y'
;

GRANT SELECT ON QNM.V_EMEA_FLEET_LEDGER TO QNMREAD;
