-- View QNM.V_EMEA_FLEET_TREATY: read-only projection of emea fleet treaty for the portal and reporting
CREATE VIEW QNM.V_EMEA_FLEET_TREATY AS
  SELECT t.TREATY_NO,
         t.FLEET_REF,
         t.UPDATED_TS,
         t.VESSEL_NAME,
         t.COUNTRY_CODE,
         t.CURRENCY_CODE,
         t.CARGO_CLASS,
         t.NET_AMOUNT,
         CASE WHEN t.STATUS_CODE = 'C' THEN 'CLOSED' ELSE 'OPEN' END AS STATE_TEXT
    FROM QNM.EMEA_FLEET_TREATY t
   WHERE t.CANCELLED_FLAG <> 'Y'
;

GRANT SELECT ON QNM.V_EMEA_FLEET_TREATY TO QNMREAD;
