-- View QNM.V_EMEA_CARGO_SLIP: read-only projection of emea cargo slip for the portal and reporting
CREATE VIEW QNM.V_EMEA_CARGO_SLIP AS
  SELECT t.SLIP_NO,
         t.CARGO_REF,
         t.QUANTITY,
         t.CARGO_CLASS,
         t.PRIORITY,
         t.PORT_OF_LOADING,
         t.VESSEL_NAME,
         t.SUM_INSURED,
         CASE WHEN t.STATUS_CODE = 'C' THEN 'CLOSED' ELSE 'OPEN' END AS STATE_TEXT
    FROM QNM.EMEA_CARGO_SLIP t
   WHERE t.SLIP_NO IS NOT NULL
;

GRANT SELECT ON QNM.V_EMEA_CARGO_SLIP TO QNMREAD;
