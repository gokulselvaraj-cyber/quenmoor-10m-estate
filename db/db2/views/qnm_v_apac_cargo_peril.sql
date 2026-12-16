-- View QNM.V_APAC_CARGO_PERIL: read-only projection of apac cargo peril for the portal and reporting
CREATE VIEW QNM.V_APAC_CARGO_PERIL AS
  SELECT t.PERIL_NO,
         t.CARGO_REF,
         t.UPDATED_TS,
         t.RATE_PCT,
         t.CARGO_CLASS,
         t.PRIORITY,
         t.TREATY_REF,
         t.CREATED_BY,
         CASE WHEN t.STATUS_CODE = 'C' THEN 'CLOSED' ELSE 'OPEN' END AS STATE_TEXT
    FROM QNM.APAC_CARGO_PERIL t
   WHERE t.PERIL_NO IS NOT NULL
;

GRANT SELECT ON QNM.V_APAC_CARGO_PERIL TO QNMREAD;
