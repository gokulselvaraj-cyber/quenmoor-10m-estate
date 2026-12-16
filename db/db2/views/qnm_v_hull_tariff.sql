-- View QNM.V_HULL_TARIFF: read-only projection of hull tariff for the portal and reporting
CREATE VIEW QNM.V_HULL_TARIFF AS
  SELECT t.TARIFF_NO,
         t.HULL_REF,
         t.COUNTRY_CODE,
         t.CURRENCY_CODE,
         t.CREATED_TS,
         t.CONTAINER_COUNT,
         t.VESSEL_NAME,
         t.CREATED_BY,
         CASE WHEN t.STATUS_CODE = 'C' THEN 'CLOSED' ELSE 'OPEN' END AS STATE_TEXT
    FROM QNM.HULL_TARIFF t
   WHERE t.CANCELLED_FLAG <> 'Y'
;

GRANT SELECT ON QNM.V_HULL_TARIFF TO QNMREAD;
