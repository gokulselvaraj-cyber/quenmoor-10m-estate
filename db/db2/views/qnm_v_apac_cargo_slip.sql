-- View QNM.V_APAC_CARGO_SLIP: read-only projection of apac cargo slip for the portal and reporting
CREATE VIEW QNM.V_APAC_CARGO_SLIP AS
  SELECT t.SLIP_NO,
         t.CARGO_REF,
         t.CREATED_TS,
         t.CARGO_CLASS,
         t.SURVEYOR_REF,
         t.RATE_PCT,
         t.COUNTRY_CODE,
         t.PORT_OF_DISCHARGE,
         CASE WHEN t.STATUS_CODE = 'C' THEN 'CLOSED' ELSE 'OPEN' END AS STATE_TEXT
    FROM QNM.APAC_CARGO_SLIP t
   WHERE t.SLIP_NO IS NOT NULL
;

GRANT SELECT ON QNM.V_APAC_CARGO_SLIP TO QNMREAD;
