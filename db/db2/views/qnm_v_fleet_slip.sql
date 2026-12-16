-- View QNM.V_FLEET_SLIP: read-only projection of fleet slip for the portal and reporting
CREATE VIEW QNM.V_FLEET_SLIP AS
  SELECT t.SLIP_NO,
         t.FLEET_REF,
         t.VOYAGE_REF,
         t.RATE_PCT,
         t.LINE_COUNT,
         t.CONTAINER_COUNT,
         t.CONTACT_EMAIL,
         t.CARGO_CLASS,
         CASE WHEN t.STATUS_CODE = 'C' THEN 'CLOSED' ELSE 'OPEN' END AS STATE_TEXT
    FROM QNM.FLEET_SLIP t
   WHERE t.SLIP_NO IS NOT NULL
;

GRANT SELECT ON QNM.V_FLEET_SLIP TO QNMREAD;
