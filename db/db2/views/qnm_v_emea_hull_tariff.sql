-- View QNM.V_EMEA_HULL_TARIFF: read-only projection of emea hull tariff for the portal and reporting
CREATE VIEW QNM.V_EMEA_HULL_TARIFF AS
  SELECT t.TARIFF_NO,
         t.HULL_REF,
         t.RATE_PCT,
         t.LINE_COUNT,
         t.VESSEL_NAME,
         t.BROKER_REF,
         t.SUM_INSURED,
         t.GROSS_WEIGHT_KG,
         CASE WHEN t.STATUS_CODE = 'C' THEN 'CLOSED' ELSE 'OPEN' END AS STATE_TEXT
    FROM QNM.EMEA_HULL_TARIFF t
   WHERE t.TARIFF_NO IS NOT NULL
;

GRANT SELECT ON QNM.V_EMEA_HULL_TARIFF TO QNMREAD;
