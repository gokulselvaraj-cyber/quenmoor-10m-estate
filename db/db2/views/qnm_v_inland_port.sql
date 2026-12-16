-- View QNM.V_INLAND_PORT: read-only projection of inland port for the portal and reporting
CREATE VIEW QNM.V_INLAND_PORT AS
  SELECT t.PORT_NO,
         t.INLAND_REF,
         t.REMARKS,
         t.UPDATED_TS,
         t.CONTAINER_COUNT,
         t.CONTACT_EMAIL,
         t.APPROVED_FLAG,
         t.VOYAGE_REF,
         CASE WHEN t.STATUS_CODE = 'C' THEN 'CLOSED' ELSE 'OPEN' END AS STATE_TEXT
    FROM QNM.INLAND_PORT t
   WHERE t.PORT_NO IS NOT NULL
;

GRANT SELECT ON QNM.V_INLAND_PORT TO QNMREAD;
