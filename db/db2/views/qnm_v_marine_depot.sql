-- View QNM.V_MARINE_DEPOT: read-only projection of marine depot for the portal and reporting
CREATE VIEW QNM.V_MARINE_DEPOT AS
  SELECT t.DEPOT_NO,
         t.MARINE_REF,
         t.CREATED_BY,
         t.BROKER_REF,
         t.CONTAINER_COUNT,
         t.PORT_OF_LOADING,
         t.CONTACT_EMAIL,
         t.PRIORITY,
         CASE WHEN t.STATUS_CODE = 'C' THEN 'CLOSED' ELSE 'OPEN' END AS STATE_TEXT
    FROM QNM.MARINE_DEPOT t
   WHERE t.DEPOT_NO IS NOT NULL
;

GRANT SELECT ON QNM.V_MARINE_DEPOT TO QNMREAD;
