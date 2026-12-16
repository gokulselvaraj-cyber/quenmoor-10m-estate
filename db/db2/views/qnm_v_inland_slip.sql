-- View QNM.V_INLAND_SLIP: read-only projection of inland slip for the portal and reporting
CREATE VIEW QNM.V_INLAND_SLIP AS
  SELECT t.SLIP_NO,
         t.INLAND_REF,
         t.TAX_AMOUNT,
         t.NET_AMOUNT,
         t.CARGO_CLASS,
         t.PORT_OF_DISCHARGE,
         t.COUNTRY_CODE,
         t.DEDUCTIBLE_AMOUNT,
         CASE WHEN t.STATUS_CODE = 'C' THEN 'CLOSED' ELSE 'OPEN' END AS STATE_TEXT
    FROM QNM.INLAND_SLIP t
   WHERE t.SLIP_NO IS NOT NULL
;

GRANT SELECT ON QNM.V_INLAND_SLIP TO QNMREAD;
