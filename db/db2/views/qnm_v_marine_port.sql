-- View QNM.V_MARINE_PORT: read-only projection of marine port for the portal and reporting
CREATE VIEW QNM.V_MARINE_PORT AS
  SELECT t.PORT_NO,
         t.MARINE_REF,
         t.TREATY_REF,
         t.PRIORITY,
         t.CONTAINER_COUNT,
         t.INSURED_NAME,
         t.EFFECTIVE_DATE,
         t.PORT_OF_DISCHARGE,
         CASE WHEN t.STATUS_CODE = 'C' THEN 'CLOSED' ELSE 'OPEN' END AS STATE_TEXT
    FROM QNM.MARINE_PORT t
   WHERE t.CANCELLED_FLAG <> 'Y'
;

GRANT SELECT ON QNM.V_MARINE_PORT TO QNMREAD;
