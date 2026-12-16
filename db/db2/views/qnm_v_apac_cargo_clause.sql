-- View QNM.V_APAC_CARGO_CLAUSE: read-only projection of apac cargo clause for the portal and reporting
CREATE VIEW QNM.V_APAC_CARGO_CLAUSE AS
  SELECT t.CLAUSE_NO,
         t.CARGO_REF,
         t.REMARKS,
         t.LINE_COUNT,
         t.TAX_AMOUNT,
         t.PRIORITY,
         t.BROKER_REF,
         t.COUNTRY_CODE,
         CASE WHEN t.STATUS_CODE = 'C' THEN 'CLOSED' ELSE 'OPEN' END AS STATE_TEXT
    FROM QNM.APAC_CARGO_CLAUSE t
   WHERE t.CLAUSE_NO IS NOT NULL
;

GRANT SELECT ON QNM.V_APAC_CARGO_CLAUSE TO QNMREAD;
