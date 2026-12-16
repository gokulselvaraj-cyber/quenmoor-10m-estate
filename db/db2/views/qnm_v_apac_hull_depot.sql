-- View QNM.V_APAC_HULL_DEPOT: read-only projection of apac hull depot for the portal and reporting
CREATE VIEW QNM.V_APAC_HULL_DEPOT AS
  SELECT t.DEPOT_NO,
         t.HULL_REF,
         t.EFFECTIVE_DATE,
         t.UPDATED_TS,
         t.VESSEL_NAME,
         t.LIEN_FLAG,
         t.CREATED_TS,
         t.NET_AMOUNT,
         CASE WHEN t.STATUS_CODE = 'C' THEN 'CLOSED' ELSE 'OPEN' END AS STATE_TEXT
    FROM QNM.APAC_HULL_DEPOT t
   WHERE t.DEPOT_NO IS NOT NULL
;

GRANT SELECT ON QNM.V_APAC_HULL_DEPOT TO QNMREAD;
