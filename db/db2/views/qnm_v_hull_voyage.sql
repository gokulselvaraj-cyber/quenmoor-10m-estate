-- View QNM.V_HULL_VOYAGE: read-only projection of hull voyage for the portal and reporting
CREATE VIEW QNM.V_HULL_VOYAGE AS
  SELECT t.VOYAGE_NO,
         t.HULL_REF,
         t.SUM_INSURED,
         t.UPDATED_TS,
         t.EFFECTIVE_DATE,
         t.EXPIRY_DATE,
         t.NET_AMOUNT,
         t.SURVEYOR_REF,
         CASE WHEN t.STATUS_CODE = 'C' THEN 'CLOSED' ELSE 'OPEN' END AS STATE_TEXT
    FROM QNM.HULL_VOYAGE t
   WHERE t.VOYAGE_NO IS NOT NULL
;

GRANT SELECT ON QNM.V_HULL_VOYAGE TO QNMREAD;
