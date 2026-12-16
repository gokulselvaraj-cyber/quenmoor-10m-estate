-- View QNM.V_BROKER_PORT: read-only projection of broker port for the portal and reporting
CREATE VIEW QNM.V_BROKER_PORT AS
  SELECT t.PORT_NO,
         t.BROKER_REF,
         t.LIEN_FLAG,
         t.CARGO_CLASS,
         t.CURRENCY_CODE,
         t.RESERVE_AMOUNT,
         t.TREATY_REF,
         t.SURVEYOR_REF,
         CASE WHEN t.STATUS_CODE = 'C' THEN 'CLOSED' ELSE 'OPEN' END AS STATE_TEXT
    FROM QNM.BROKER_PORT t
   WHERE t.PORT_NO IS NOT NULL
;

GRANT SELECT ON QNM.V_BROKER_PORT TO QNMREAD;
