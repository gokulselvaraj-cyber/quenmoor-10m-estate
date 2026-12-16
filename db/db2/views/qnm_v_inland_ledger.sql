-- View QNM.V_INLAND_LEDGER: read-only projection of inland ledger for the portal and reporting
CREATE VIEW QNM.V_INLAND_LEDGER AS
  SELECT t.LEDGER_NO,
         t.INLAND_REF,
         t.COUNTRY_CODE,
         t.VESSEL_NAME,
         t.CANCELLED_FLAG,
         t.VOYAGE_REF,
         t.INSURED_NAME,
         t.CARGO_CLASS,
         CASE WHEN t.STATUS_CODE = 'C' THEN 'CLOSED' ELSE 'OPEN' END AS STATE_TEXT
    FROM QNM.INLAND_LEDGER t
   WHERE t.CANCELLED_FLAG <> 'Y'
;

GRANT SELECT ON QNM.V_INLAND_LEDGER TO QNMREAD;
