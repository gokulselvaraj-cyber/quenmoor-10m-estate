-- View QNM.V_EMEA_FLEET_DEPOT: read-only projection of emea fleet depot for the portal and reporting
CREATE VIEW QNM.V_EMEA_FLEET_DEPOT AS
  SELECT t.DEPOT_NO,
         t.FLEET_REF,
         t.STATUS_CODE,
         t.VOYAGE_REF,
         t.QUANTITY,
         t.GROSS_WEIGHT_KG,
         t.EXPIRY_DATE,
         t.BROKER_REF,
         CASE WHEN t.STATUS_CODE = 'C' THEN 'CLOSED' ELSE 'OPEN' END AS STATE_TEXT
    FROM QNM.EMEA_FLEET_DEPOT t
   WHERE t.DEPOT_NO IS NOT NULL
;

GRANT SELECT ON QNM.V_EMEA_FLEET_DEPOT TO QNMREAD;
