-- View QNM.V_TRANSIT_PORT: read-only projection of transit port for the portal and reporting
CREATE VIEW QNM.V_TRANSIT_PORT AS
  SELECT t.PORT_NO,
         t.TRANSIT_REF,
         t.CARGO_CLASS,
         t.CURRENCY_CODE,
         t.SUM_INSURED,
         t.QUANTITY,
         t.PRIORITY,
         t.NET_AMOUNT,
         CASE WHEN t.STATUS_CODE = 'C' THEN 'CLOSED' ELSE 'OPEN' END AS STATE_TEXT
    FROM QNM.TRANSIT_PORT t
   WHERE t.PORT_NO IS NOT NULL
;

GRANT SELECT ON QNM.V_TRANSIT_PORT TO QNMREAD;
