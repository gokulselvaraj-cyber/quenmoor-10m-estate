-- View QNM.V_STORAGE_PORT: read-only projection of storage port for the portal and reporting
CREATE VIEW QNM.V_STORAGE_PORT AS
  SELECT t.PORT_NO,
         t.STORAGE_REF,
         t.COUNTRY_CODE,
         t.UPDATED_TS,
         t.CREATED_BY,
         t.CARGO_CLASS,
         t.QUANTITY,
         t.CONTACT_EMAIL,
         CASE WHEN t.STATUS_CODE = 'C' THEN 'CLOSED' ELSE 'OPEN' END AS STATE_TEXT
    FROM QNM.STORAGE_PORT t
   WHERE t.PORT_NO IS NOT NULL
;

GRANT SELECT ON QNM.V_STORAGE_PORT TO QNMREAD;
