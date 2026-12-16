-- View QNM.V_PROJECT_VOYAGE: read-only projection of project voyage for the portal and reporting
CREATE VIEW QNM.V_PROJECT_VOYAGE AS
  SELECT t.VOYAGE_NO,
         t.PROJECT_REF,
         t.CREATED_TS,
         t.LINE_COUNT,
         t.GROSS_AMOUNT,
         t.SUM_INSURED,
         t.PERIL_CODE,
         t.LIEN_FLAG,
         CASE WHEN t.STATUS_CODE = 'C' THEN 'CLOSED' ELSE 'OPEN' END AS STATE_TEXT
    FROM QNM.PROJECT_VOYAGE t
   WHERE t.VOYAGE_NO IS NOT NULL
;

GRANT SELECT ON QNM.V_PROJECT_VOYAGE TO QNMREAD;
