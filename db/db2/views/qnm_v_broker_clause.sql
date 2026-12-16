-- View QNM.V_BROKER_CLAUSE: read-only projection of broker clause for the portal and reporting
CREATE VIEW QNM.V_BROKER_CLAUSE AS
  SELECT t.CLAUSE_NO,
         t.BROKER_REF,
         t.PRIORITY,
         t.INSURED_NAME,
         t.QUANTITY,
         t.STATUS_CODE,
         t.VOYAGE_REF,
         t.COUNTRY_CODE,
         CASE WHEN t.STATUS_CODE = 'C' THEN 'CLOSED' ELSE 'OPEN' END AS STATE_TEXT
    FROM QNM.BROKER_CLAUSE t
   WHERE t.CLAUSE_NO IS NOT NULL
;

GRANT SELECT ON QNM.V_BROKER_CLAUSE TO QNMREAD;
