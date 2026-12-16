-- View QNM.V_APAC_HULL_TARIFF: read-only projection of apac hull tariff for the portal and reporting
CREATE VIEW QNM.V_APAC_HULL_TARIFF AS
  SELECT t.TARIFF_NO,
         t.HULL_REF,
         t.UPDATED_TS,
         t.CREATED_TS,
         t.CREATED_BY,
         t.GROSS_WEIGHT_KG,
         t.LINE_COUNT,
         t.SUM_INSURED,
         CASE WHEN t.STATUS_CODE = 'C' THEN 'CLOSED' ELSE 'OPEN' END AS STATE_TEXT
    FROM QNM.APAC_HULL_TARIFF t
   WHERE t.TARIFF_NO IS NOT NULL
;

GRANT SELECT ON QNM.V_APAC_HULL_TARIFF TO QNMREAD;
