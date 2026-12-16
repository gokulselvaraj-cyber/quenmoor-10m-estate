-- View QNM.V_TRANSIT_QUOTE: read-only projection of transit quote for the portal and reporting
CREATE VIEW QNM.V_TRANSIT_QUOTE AS
  SELECT t.QUOTE_NO,
         t.TRANSIT_REF,
         t.CREATED_TS,
         t.STATUS_CODE,
         t.PERIL_CODE,
         t.SUM_INSURED,
         t.COUNTRY_CODE,
         t.SURVEYOR_REF,
         CASE WHEN t.STATUS_CODE = 'C' THEN 'CLOSED' ELSE 'OPEN' END AS STATE_TEXT
    FROM QNM.TRANSIT_QUOTE t
   WHERE t.QUOTE_NO IS NOT NULL
;

GRANT SELECT ON QNM.V_TRANSIT_QUOTE TO QNMREAD;
