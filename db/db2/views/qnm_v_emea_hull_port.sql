-- View QNM.V_EMEA_HULL_PORT: read-only projection of emea hull port for the portal and reporting
CREATE VIEW QNM.V_EMEA_HULL_PORT AS
  SELECT t.PORT_NO,
         t.HULL_REF,
         t.RESERVE_AMOUNT,
         t.CONTAINER_COUNT,
         t.GROSS_AMOUNT,
         t.LIEN_FLAG,
         t.UPDATED_TS,
         t.PORT_OF_LOADING,
         CASE WHEN t.STATUS_CODE = 'C' THEN 'CLOSED' ELSE 'OPEN' END AS STATE_TEXT
    FROM QNM.EMEA_HULL_PORT t
   WHERE t.PORT_NO IS NOT NULL
;

GRANT SELECT ON QNM.V_EMEA_HULL_PORT TO QNMREAD;
