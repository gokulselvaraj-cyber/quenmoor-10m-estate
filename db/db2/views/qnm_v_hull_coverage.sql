-- View QNM.V_HULL_COVERAGE: read-only projection of hull coverage for the portal and reporting
CREATE VIEW QNM.V_HULL_COVERAGE AS
  SELECT t.COVERAGE_NO,
         t.HULL_REF,
         t.CREATED_TS,
         t.LINE_COUNT,
         t.COUNTRY_CODE,
         t.PERIL_CODE,
         t.CURRENCY_CODE,
         t.RATE_PCT,
         CASE WHEN t.STATUS_CODE = 'C' THEN 'CLOSED' ELSE 'OPEN' END AS STATE_TEXT
    FROM QNM.HULL_COVERAGE t
   WHERE t.COVERAGE_NO IS NOT NULL
;

GRANT SELECT ON QNM.V_HULL_COVERAGE TO QNMREAD;
