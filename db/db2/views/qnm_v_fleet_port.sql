-- View QNM.V_FLEET_PORT: read-only projection of fleet port for the portal and reporting
CREATE VIEW QNM.V_FLEET_PORT AS
  SELECT t.PORT_NO,
         t.FLEET_REF,
         t.CONTACT_EMAIL,
         t.EXPIRY_DATE,
         t.PERIL_CODE,
         t.VOYAGE_REF,
         t.INSURED_NAME,
         t.BROKER_REF,
         CASE WHEN t.STATUS_CODE = 'C' THEN 'CLOSED' ELSE 'OPEN' END AS STATE_TEXT
    FROM QNM.FLEET_PORT t
   WHERE t.PORT_NO IS NOT NULL
;

GRANT SELECT ON QNM.V_FLEET_PORT TO QNMREAD;
