-- View QNM.V_HULL_CLAUSE: read-only projection of hull clause for the portal and reporting
CREATE VIEW QNM.V_HULL_CLAUSE AS
  SELECT t.CLAUSE_NO,
         t.HULL_REF,
         t.DEDUCTIBLE_AMOUNT,
         t.PORT_OF_LOADING,
         t.LIEN_FLAG,
         t.VESSEL_NAME,
         t.TAX_AMOUNT,
         t.CREATED_BY,
         CASE WHEN t.STATUS_CODE = 'C' THEN 'CLOSED' ELSE 'OPEN' END AS STATE_TEXT
    FROM QNM.HULL_CLAUSE t
   WHERE t.CLAUSE_NO IS NOT NULL
;

GRANT SELECT ON QNM.V_HULL_CLAUSE TO QNMREAD;
