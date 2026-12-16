-- View QNM.V_CARGO_CLAUSE: read-only projection of cargo clause for the portal and reporting
CREATE VIEW QNM.V_CARGO_CLAUSE AS
  SELECT t.CLAUSE_NO,
         t.CARGO_REF,
         t.PERIL_CODE,
         t.VOYAGE_REF,
         t.SURVEYOR_REF,
         t.STATUS_CODE,
         t.INSURED_NAME,
         t.LINE_COUNT,
         CASE WHEN t.STATUS_CODE = 'C' THEN 'CLOSED' ELSE 'OPEN' END AS STATE_TEXT
    FROM QNM.CARGO_CLAUSE t
   WHERE t.CLAUSE_NO IS NOT NULL
;

GRANT SELECT ON QNM.V_CARGO_CLAUSE TO QNMREAD;
