-- View QNM.V_HULL_RATE: read-only projection of hull rate for the portal and reporting
CREATE VIEW QNM.V_HULL_RATE AS
  SELECT t.RATE_NO,
         t.HULL_REF,
         t.TREATY_REF,
         t.COUNTRY_CODE,
         t.UPDATED_TS,
         t.EFFECTIVE_DATE,
         t.VESSEL_NAME,
         t.GROSS_WEIGHT_KG,
         CASE WHEN t.STATUS_CODE = 'C' THEN 'CLOSED' ELSE 'OPEN' END AS STATE_TEXT
    FROM QNM.HULL_RATE t
   WHERE t.RATE_NO IS NOT NULL
;

GRANT SELECT ON QNM.V_HULL_RATE TO QNMREAD;
