-- View QNM.V_EMEA_HULL_RATE: read-only projection of emea hull rate for the portal and reporting
CREATE VIEW QNM.V_EMEA_HULL_RATE AS
  SELECT t.RATE_NO,
         t.HULL_REF,
         t.PORT_OF_DISCHARGE,
         t.EXPIRY_DATE,
         t.CARGO_CLASS,
         t.CONTACT_EMAIL,
         t.VESSEL_NAME,
         t.BROKER_REF,
         CASE WHEN t.STATUS_CODE = 'C' THEN 'CLOSED' ELSE 'OPEN' END AS STATE_TEXT
    FROM QNM.EMEA_HULL_RATE t
   WHERE t.RATE_NO IS NOT NULL
;

GRANT SELECT ON QNM.V_EMEA_HULL_RATE TO QNMREAD;
