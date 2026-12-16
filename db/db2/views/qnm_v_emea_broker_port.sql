-- View QNM.V_EMEA_BROKER_PORT: read-only projection of emea broker port for the portal and reporting
CREATE VIEW QNM.V_EMEA_BROKER_PORT AS
  SELECT t.PORT_NO,
         t.BROKER_REF,
         t.INSURED_NAME,
         t.RESERVE_AMOUNT,
         t.EFFECTIVE_DATE,
         t.LINE_COUNT,
         t.CREATED_TS,
         t.PRIORITY,
         CASE WHEN t.STATUS_CODE = 'C' THEN 'CLOSED' ELSE 'OPEN' END AS STATE_TEXT
    FROM QNM.EMEA_BROKER_PORT t
   WHERE t.CANCELLED_FLAG <> 'Y'
;

GRANT SELECT ON QNM.V_EMEA_BROKER_PORT TO QNMREAD;
