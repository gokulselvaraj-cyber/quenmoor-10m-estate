-- View QNM.V_EMEA_FLEET_PORT: read-only projection of emea fleet port for the portal and reporting
CREATE VIEW QNM.V_EMEA_FLEET_PORT AS
  SELECT t.PORT_NO,
         t.FLEET_REF,
         t.GROSS_AMOUNT,
         t.APPROVED_FLAG,
         t.NET_AMOUNT,
         t.UPDATED_TS,
         t.LINE_COUNT,
         t.PORT_OF_DISCHARGE,
         CASE WHEN t.STATUS_CODE = 'C' THEN 'CLOSED' ELSE 'OPEN' END AS STATE_TEXT
    FROM QNM.EMEA_FLEET_PORT t
   WHERE t.PORT_NO IS NOT NULL
;

GRANT SELECT ON QNM.V_EMEA_FLEET_PORT TO QNMREAD;
