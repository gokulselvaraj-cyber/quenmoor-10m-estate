-- View QNM.V_EMEA_CARGO_RATE: read-only projection of emea cargo rate for the portal and reporting
CREATE VIEW QNM.V_EMEA_CARGO_RATE AS
  SELECT t.RATE_NO,
         t.CARGO_REF,
         t.GROSS_AMOUNT,
         t.CARGO_CLASS,
         t.CONTACT_EMAIL,
         t.APPROVED_FLAG,
         t.RATE_PCT,
         t.CREATED_BY,
         CASE WHEN t.STATUS_CODE = 'C' THEN 'CLOSED' ELSE 'OPEN' END AS STATE_TEXT
    FROM QNM.EMEA_CARGO_RATE t
   WHERE t.RATE_NO IS NOT NULL
;

GRANT SELECT ON QNM.V_EMEA_CARGO_RATE TO QNMREAD;
