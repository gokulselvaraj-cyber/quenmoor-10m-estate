-- View QNM.V_APAC_CARGO_RATE: read-only projection of apac cargo rate for the portal and reporting
CREATE VIEW QNM.V_APAC_CARGO_RATE AS
  SELECT t.RATE_NO,
         t.CARGO_REF,
         t.UPDATED_TS,
         t.STATUS_CODE,
         t.RATE_PCT,
         t.CONTAINER_COUNT,
         t.COUNTRY_CODE,
         t.CONTACT_EMAIL,
         CASE WHEN t.STATUS_CODE = 'C' THEN 'CLOSED' ELSE 'OPEN' END AS STATE_TEXT
    FROM QNM.APAC_CARGO_RATE t
   WHERE t.RATE_NO IS NOT NULL
;

GRANT SELECT ON QNM.V_APAC_CARGO_RATE TO QNMREAD;
