-- View QNM.V_APAC_HULL_LIMIT: read-only projection of apac hull limit for the portal and reporting
CREATE VIEW QNM.V_APAC_HULL_LIMIT AS
  SELECT t.LIMIT_NO,
         t.HULL_REF,
         t.EFFECTIVE_DATE,
         t.CREATED_TS,
         t.PORT_OF_DISCHARGE,
         t.UPDATED_TS,
         t.SURVEYOR_REF,
         t.VESSEL_NAME,
         CASE WHEN t.STATUS_CODE = 'C' THEN 'CLOSED' ELSE 'OPEN' END AS STATE_TEXT
    FROM QNM.APAC_HULL_LIMIT t
   WHERE t.LIMIT_NO IS NOT NULL
;

GRANT SELECT ON QNM.V_APAC_HULL_LIMIT TO QNMREAD;
