-- View QNM.V_APAC_MARINE_RATE: read-only projection of apac marine rate for the portal and reporting
CREATE VIEW QNM.V_APAC_MARINE_RATE AS
  SELECT t.RATE_NO,
         t.MARINE_REF,
         t.RESERVE_AMOUNT,
         t.COUNTRY_CODE,
         t.UPDATED_TS,
         t.CREATED_BY,
         t.GROSS_WEIGHT_KG,
         t.LIEN_FLAG,
         CASE WHEN t.STATUS_CODE = 'C' THEN 'CLOSED' ELSE 'OPEN' END AS STATE_TEXT
    FROM QNM.APAC_MARINE_RATE t
   WHERE t.RATE_NO IS NOT NULL
;

GRANT SELECT ON QNM.V_APAC_MARINE_RATE TO QNMREAD;
