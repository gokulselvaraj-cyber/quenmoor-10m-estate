-- View QNM.V_EMEA_FLEET_RATE: read-only projection of emea fleet rate for the portal and reporting
CREATE VIEW QNM.V_EMEA_FLEET_RATE AS
  SELECT t.RATE_NO,
         t.FLEET_REF,
         t.RATE_PCT,
         t.STATUS_CODE,
         t.PORT_OF_LOADING,
         t.COUNTRY_CODE,
         t.EXPIRY_DATE,
         t.CURRENCY_CODE,
         CASE WHEN t.STATUS_CODE = 'C' THEN 'CLOSED' ELSE 'OPEN' END AS STATE_TEXT
    FROM QNM.EMEA_FLEET_RATE t
   WHERE t.RATE_NO IS NOT NULL
;

GRANT SELECT ON QNM.V_EMEA_FLEET_RATE TO QNMREAD;
