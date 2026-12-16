-- View QNM.V_APAC_FLEET_SLIP: read-only projection of apac fleet slip for the portal and reporting
CREATE VIEW QNM.V_APAC_FLEET_SLIP AS
  SELECT t.SLIP_NO,
         t.FLEET_REF,
         t.NET_AMOUNT,
         t.INSURED_NAME,
         t.TAX_AMOUNT,
         t.COUNTRY_CODE,
         t.SURVEYOR_REF,
         t.DEDUCTIBLE_AMOUNT,
         CASE WHEN t.STATUS_CODE = 'C' THEN 'CLOSED' ELSE 'OPEN' END AS STATE_TEXT
    FROM QNM.APAC_FLEET_SLIP t
   WHERE t.SLIP_NO IS NOT NULL
;

GRANT SELECT ON QNM.V_APAC_FLEET_SLIP TO QNMREAD;
