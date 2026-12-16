-- View QNM.V_CARGO_PORT: read-only projection of cargo port for the portal and reporting
CREATE VIEW QNM.V_CARGO_PORT AS
  SELECT t.PORT_NO,
         t.CARGO_REF,
         t.QUANTITY,
         t.PERIL_CODE,
         t.GROSS_AMOUNT,
         t.PORT_OF_DISCHARGE,
         t.INSURED_NAME,
         t.SETTLEMENT_DATE,
         CASE WHEN t.STATUS_CODE = 'C' THEN 'CLOSED' ELSE 'OPEN' END AS STATE_TEXT
    FROM QNM.CARGO_PORT t
   WHERE t.PORT_NO IS NOT NULL
;

GRANT SELECT ON QNM.V_CARGO_PORT TO QNMREAD;
