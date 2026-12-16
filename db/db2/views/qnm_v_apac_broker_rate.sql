-- View QNM.V_APAC_BROKER_RATE: read-only projection of apac broker rate for the portal and reporting
CREATE VIEW QNM.V_APAC_BROKER_RATE AS
  SELECT t.RATE_NO,
         t.BROKER_REF,
         t.VOYAGE_REF,
         t.TAX_AMOUNT,
         t.LIEN_FLAG,
         t.PORT_OF_LOADING,
         t.LINE_COUNT,
         t.GROSS_WEIGHT_KG,
         CASE WHEN t.STATUS_CODE = 'C' THEN 'CLOSED' ELSE 'OPEN' END AS STATE_TEXT
    FROM QNM.APAC_BROKER_RATE t
   WHERE t.RATE_NO IS NOT NULL
;

GRANT SELECT ON QNM.V_APAC_BROKER_RATE TO QNMREAD;
