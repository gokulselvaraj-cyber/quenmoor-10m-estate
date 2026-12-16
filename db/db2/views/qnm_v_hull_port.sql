-- View QNM.V_HULL_PORT: read-only projection of hull port for the portal and reporting
CREATE VIEW QNM.V_HULL_PORT AS
  SELECT t.PORT_NO,
         t.HULL_REF,
         t.GROSS_AMOUNT,
         t.CURRENCY_CODE,
         t.CARGO_CLASS,
         t.PRIORITY,
         t.TREATY_REF,
         t.REMARKS,
         CASE WHEN t.STATUS_CODE = 'C' THEN 'CLOSED' ELSE 'OPEN' END AS STATE_TEXT
    FROM QNM.HULL_PORT t
   WHERE t.PORT_NO IS NOT NULL
;

GRANT SELECT ON QNM.V_HULL_PORT TO QNMREAD;
