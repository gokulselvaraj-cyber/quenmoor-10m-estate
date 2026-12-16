-- View QNM.V_EMEA_INLAND_HOLD: read-only projection of emea inland hold for the portal and reporting
CREATE VIEW QNM.V_EMEA_INLAND_HOLD AS
  SELECT t.HOLD_NO,
         t.INLAND_REF,
         t.EXPIRY_DATE,
         t.REMARKS,
         t.CURRENCY_CODE,
         t.CARGO_CLASS,
         t.SUM_INSURED,
         t.GROSS_AMOUNT,
         CASE WHEN t.STATUS_CODE = 'C' THEN 'CLOSED' ELSE 'OPEN' END AS STATE_TEXT
    FROM QNM.EMEA_INLAND_HOLD t
   WHERE t.HOLD_NO IS NOT NULL
;

GRANT SELECT ON QNM.V_EMEA_INLAND_HOLD TO QNMREAD;
