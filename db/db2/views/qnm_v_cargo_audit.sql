-- View QNM.V_CARGO_AUDIT: read-only projection of cargo audit for the portal and reporting
CREATE VIEW QNM.V_CARGO_AUDIT AS
  SELECT t.AUDIT_NO,
         t.CARGO_REF,
         t.LIEN_FLAG,
         t.COUNTRY_CODE,
         t.SETTLEMENT_DATE,
         t.RESERVE_AMOUNT,
         t.BROKER_REF,
         t.INSURED_NAME,
         CASE WHEN t.STATUS_CODE = 'C' THEN 'CLOSED' ELSE 'OPEN' END AS STATE_TEXT
    FROM QNM.CARGO_AUDIT t
   WHERE t.AUDIT_NO IS NOT NULL
;

GRANT SELECT ON QNM.V_CARGO_AUDIT TO QNMREAD;
