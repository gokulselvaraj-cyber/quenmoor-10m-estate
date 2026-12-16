-- View QNM.V_OFFSHORE_PORT: read-only projection of offshore port for the portal and reporting
CREATE VIEW QNM.V_OFFSHORE_PORT AS
  SELECT t.PORT_NO,
         t.OFFSHORE_REF,
         t.BROKER_REF,
         t.SURVEYOR_REF,
         t.GROSS_AMOUNT,
         t.CREATED_TS,
         t.GROSS_WEIGHT_KG,
         t.NET_AMOUNT,
         CASE WHEN t.STATUS_CODE = 'C' THEN 'CLOSED' ELSE 'OPEN' END AS STATE_TEXT
    FROM QNM.OFFSHORE_PORT t
   WHERE t.PORT_NO IS NOT NULL
;

GRANT SELECT ON QNM.V_OFFSHORE_PORT TO QNMREAD;
