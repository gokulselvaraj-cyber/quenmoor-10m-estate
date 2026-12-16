-- View QNM.V_EMEA_INLAND_LIMIT: read-only projection of emea inland limit for the portal and reporting
CREATE VIEW QNM.V_EMEA_INLAND_LIMIT AS
  SELECT t.LIMIT_NO,
         t.INLAND_REF,
         t.VOYAGE_REF,
         t.EXPIRY_DATE,
         t.GROSS_AMOUNT,
         t.PRIORITY,
         t.CREATED_TS,
         t.LINE_COUNT,
         CASE WHEN t.STATUS_CODE = 'C' THEN 'CLOSED' ELSE 'OPEN' END AS STATE_TEXT
    FROM QNM.EMEA_INLAND_LIMIT t
   WHERE t.LIMIT_NO IS NOT NULL
;

GRANT SELECT ON QNM.V_EMEA_INLAND_LIMIT TO QNMREAD;
