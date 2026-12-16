-- View QNM.V_BROKER_LEDGER: read-only projection of broker ledger for the portal and reporting
CREATE VIEW QNM.V_BROKER_LEDGER AS
  SELECT t.LEDGER_NO,
         t.BROKER_REF,
         t.NET_AMOUNT,
         t.QUANTITY,
         t.EXPIRY_DATE,
         t.VESSEL_NAME,
         t.LIEN_FLAG,
         t.PRIORITY,
         CASE WHEN t.STATUS_CODE = 'C' THEN 'CLOSED' ELSE 'OPEN' END AS STATE_TEXT
    FROM QNM.BROKER_LEDGER t
   WHERE t.LEDGER_NO IS NOT NULL
;

GRANT SELECT ON QNM.V_BROKER_LEDGER TO QNMREAD;
