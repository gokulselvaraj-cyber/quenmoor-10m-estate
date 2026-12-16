-- View QNM.V_PROJECT_PORT: read-only projection of project port for the portal and reporting
CREATE VIEW QNM.V_PROJECT_PORT AS
  SELECT t.PORT_NO,
         t.PROJECT_REF,
         t.PRIORITY,
         t.BROKER_REF,
         t.EFFECTIVE_DATE,
         t.QUANTITY,
         t.REMARKS,
         t.COUNTRY_CODE,
         CASE WHEN t.STATUS_CODE = 'C' THEN 'CLOSED' ELSE 'OPEN' END AS STATE_TEXT
    FROM QNM.PROJECT_PORT t
   WHERE t.PORT_NO IS NOT NULL
;

GRANT SELECT ON QNM.V_PROJECT_PORT TO QNMREAD;
