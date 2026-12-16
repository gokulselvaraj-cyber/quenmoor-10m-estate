-- View QNM.V_EMEA_CARGO_PORT: read-only projection of emea cargo port for the portal and reporting
CREATE VIEW QNM.V_EMEA_CARGO_PORT AS
  SELECT t.PORT_NO,
         t.CARGO_REF,
         t.RESERVE_AMOUNT,
         t.APPROVED_FLAG,
         t.GROSS_WEIGHT_KG,
         t.INSURED_NAME,
         t.PERIL_CODE,
         t.CANCELLED_FLAG,
         CASE WHEN t.STATUS_CODE = 'C' THEN 'CLOSED' ELSE 'OPEN' END AS STATE_TEXT
    FROM QNM.EMEA_CARGO_PORT t
   WHERE t.CANCELLED_FLAG <> 'Y'
;

GRANT SELECT ON QNM.V_EMEA_CARGO_PORT TO QNMREAD;
