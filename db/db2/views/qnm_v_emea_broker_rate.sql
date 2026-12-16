-- View QNM.V_EMEA_BROKER_RATE: read-only projection of emea broker rate for the portal and reporting
CREATE VIEW QNM.V_EMEA_BROKER_RATE AS
  SELECT t.RATE_NO,
         t.BROKER_REF,
         t.STATUS_CODE,
         t.COUNTRY_CODE,
         t.SUM_INSURED,
         t.TREATY_REF,
         t.QUANTITY,
         t.CONTAINER_COUNT,
         CASE WHEN t.STATUS_CODE = 'C' THEN 'CLOSED' ELSE 'OPEN' END AS STATE_TEXT
    FROM QNM.EMEA_BROKER_RATE t
   WHERE t.RATE_NO IS NOT NULL
;

GRANT SELECT ON QNM.V_EMEA_BROKER_RATE TO QNMREAD;
