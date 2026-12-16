-- View QNM.V_EMEA_FLEET_SLIP: read-only projection of emea fleet slip for the portal and reporting
CREATE VIEW QNM.V_EMEA_FLEET_SLIP AS
  SELECT t.SLIP_NO,
         t.FLEET_REF,
         t.CREATED_BY,
         t.COUNTRY_CODE,
         t.STATUS_CODE,
         t.TAX_AMOUNT,
         t.PORT_OF_DISCHARGE,
         t.GROSS_WEIGHT_KG,
         CASE WHEN t.STATUS_CODE = 'C' THEN 'CLOSED' ELSE 'OPEN' END AS STATE_TEXT
    FROM QNM.EMEA_FLEET_SLIP t
   WHERE t.SLIP_NO IS NOT NULL
;

GRANT SELECT ON QNM.V_EMEA_FLEET_SLIP TO QNMREAD;
