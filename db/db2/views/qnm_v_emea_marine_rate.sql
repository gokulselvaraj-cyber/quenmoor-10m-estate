-- View QNM.V_EMEA_MARINE_RATE: read-only projection of emea marine rate for the portal and reporting
CREATE VIEW QNM.V_EMEA_MARINE_RATE AS
  SELECT t.RATE_NO,
         t.MARINE_REF,
         t.TREATY_REF,
         t.TAX_AMOUNT,
         t.INSURED_NAME,
         t.REMARKS,
         t.CURRENCY_CODE,
         t.CONTAINER_COUNT,
         CASE WHEN t.STATUS_CODE = 'C' THEN 'CLOSED' ELSE 'OPEN' END AS STATE_TEXT
    FROM QNM.EMEA_MARINE_RATE t
   WHERE t.RATE_NO IS NOT NULL
;

GRANT SELECT ON QNM.V_EMEA_MARINE_RATE TO QNMREAD;
