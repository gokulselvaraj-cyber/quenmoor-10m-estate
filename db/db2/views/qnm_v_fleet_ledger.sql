-- View QNM.V_FLEET_LEDGER: read-only projection of fleet ledger for the portal and reporting
CREATE VIEW QNM.V_FLEET_LEDGER AS
  SELECT t.LEDGER_NO,
         t.FLEET_REF,
         t.TREATY_REF,
         t.UPDATED_TS,
         t.VOYAGE_REF,
         t.BROKER_REF,
         t.LIEN_FLAG,
         t.VESSEL_NAME,
         CASE WHEN t.STATUS_CODE = 'C' THEN 'CLOSED' ELSE 'OPEN' END AS STATE_TEXT
    FROM QNM.FLEET_LEDGER t
   WHERE t.LEDGER_NO IS NOT NULL
;

GRANT SELECT ON QNM.V_FLEET_LEDGER TO QNMREAD;
