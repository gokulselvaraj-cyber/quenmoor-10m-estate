-- View QNM.V_FLEET_DEPOT: read-only projection of fleet depot for the portal and reporting
CREATE VIEW QNM.V_FLEET_DEPOT AS
  SELECT t.DEPOT_NO,
         t.FLEET_REF,
         t.INSURED_NAME,
         t.TAX_AMOUNT,
         t.REMARKS,
         t.SURVEYOR_REF,
         t.LIEN_FLAG,
         t.PORT_OF_LOADING,
         CASE WHEN t.STATUS_CODE = 'C' THEN 'CLOSED' ELSE 'OPEN' END AS STATE_TEXT
    FROM QNM.FLEET_DEPOT t
   WHERE t.DEPOT_NO IS NOT NULL
;

GRANT SELECT ON QNM.V_FLEET_DEPOT TO QNMREAD;
