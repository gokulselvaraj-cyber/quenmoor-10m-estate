-- View QNM.V_APAC_CARGO_LIMIT: read-only projection of apac cargo limit for the portal and reporting
CREATE VIEW QNM.V_APAC_CARGO_LIMIT AS
  SELECT t.LIMIT_NO,
         t.CARGO_REF,
         t.PRIORITY,
         t.INSURED_NAME,
         t.LINE_COUNT,
         t.LIEN_FLAG,
         t.APPROVED_FLAG,
         t.SURVEYOR_REF,
         CASE WHEN t.STATUS_CODE = 'C' THEN 'CLOSED' ELSE 'OPEN' END AS STATE_TEXT
    FROM QNM.APAC_CARGO_LIMIT t
   WHERE t.LIMIT_NO IS NOT NULL
;

GRANT SELECT ON QNM.V_APAC_CARGO_LIMIT TO QNMREAD;
