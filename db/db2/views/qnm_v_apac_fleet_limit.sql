-- View QNM.V_APAC_FLEET_LIMIT: read-only projection of apac fleet limit for the portal and reporting
CREATE VIEW QNM.V_APAC_FLEET_LIMIT AS
  SELECT t.LIMIT_NO,
         t.FLEET_REF,
         t.QUANTITY,
         t.PORT_OF_LOADING,
         t.CREATED_BY,
         t.PERIL_CODE,
         t.BROKER_REF,
         t.LIEN_FLAG,
         CASE WHEN t.STATUS_CODE = 'C' THEN 'CLOSED' ELSE 'OPEN' END AS STATE_TEXT
    FROM QNM.APAC_FLEET_LIMIT t
   WHERE t.LIMIT_NO IS NOT NULL
;

GRANT SELECT ON QNM.V_APAC_FLEET_LIMIT TO QNMREAD;
