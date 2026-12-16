-- View QNM.V_EMEA_CARGO_AUDIT: read-only projection of emea cargo audit for the portal and reporting
CREATE VIEW QNM.V_EMEA_CARGO_AUDIT AS
  SELECT t.AUDIT_NO,
         t.CARGO_REF,
         t.PRIORITY,
         t.UPDATED_TS,
         t.SURVEYOR_REF,
         t.LIEN_FLAG,
         t.SUM_INSURED,
         t.APPROVED_FLAG,
         CASE WHEN t.STATUS_CODE = 'C' THEN 'CLOSED' ELSE 'OPEN' END AS STATE_TEXT
    FROM QNM.EMEA_CARGO_AUDIT t
   WHERE t.AUDIT_NO IS NOT NULL
;

GRANT SELECT ON QNM.V_EMEA_CARGO_AUDIT TO QNMREAD;
