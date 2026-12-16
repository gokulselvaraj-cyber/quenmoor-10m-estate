-- View QNM.V_EMEA_HULL_SLIP: read-only projection of emea hull slip for the portal and reporting
CREATE VIEW QNM.V_EMEA_HULL_SLIP AS
  SELECT t.SLIP_NO,
         t.HULL_REF,
         t.BROKER_REF,
         t.INSURED_NAME,
         t.PERIL_CODE,
         t.PORT_OF_LOADING,
         t.CONTAINER_COUNT,
         t.LIEN_FLAG,
         CASE WHEN t.STATUS_CODE = 'C' THEN 'CLOSED' ELSE 'OPEN' END AS STATE_TEXT
    FROM QNM.EMEA_HULL_SLIP t
   WHERE t.SLIP_NO IS NOT NULL
;

GRANT SELECT ON QNM.V_EMEA_HULL_SLIP TO QNMREAD;
