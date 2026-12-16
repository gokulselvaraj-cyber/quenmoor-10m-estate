-- View QNM.V_EMEA_HULL_DEPOT: read-only projection of emea hull depot for the portal and reporting
CREATE VIEW QNM.V_EMEA_HULL_DEPOT AS
  SELECT t.DEPOT_NO,
         t.HULL_REF,
         t.CANCELLED_FLAG,
         t.PORT_OF_DISCHARGE,
         t.COUNTRY_CODE,
         t.CREATED_TS,
         t.EFFECTIVE_DATE,
         t.REMARKS,
         CASE WHEN t.STATUS_CODE = 'C' THEN 'CLOSED' ELSE 'OPEN' END AS STATE_TEXT
    FROM QNM.EMEA_HULL_DEPOT t
   WHERE t.CANCELLED_FLAG <> 'Y'
;

GRANT SELECT ON QNM.V_EMEA_HULL_DEPOT TO QNMREAD;
