-- View QNM.V_EMEA_HULL_LEDGER: read-only projection of emea hull ledger for the portal and reporting
CREATE VIEW QNM.V_EMEA_HULL_LEDGER AS
  SELECT t.LEDGER_NO,
         t.HULL_REF,
         t.CREATED_BY,
         t.SURVEYOR_REF,
         t.LIEN_FLAG,
         t.STATUS_CODE,
         t.TREATY_REF,
         t.REMARKS,
         CASE WHEN t.STATUS_CODE = 'C' THEN 'CLOSED' ELSE 'OPEN' END AS STATE_TEXT
    FROM QNM.EMEA_HULL_LEDGER t
   WHERE t.LEDGER_NO IS NOT NULL
;

GRANT SELECT ON QNM.V_EMEA_HULL_LEDGER TO QNMREAD;
