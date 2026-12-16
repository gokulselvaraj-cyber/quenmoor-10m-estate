-- View QNM.V_HULL_DEPOT: read-only projection of hull depot for the portal and reporting
CREATE VIEW QNM.V_HULL_DEPOT AS
  SELECT t.DEPOT_NO,
         t.HULL_REF,
         t.PORT_OF_DISCHARGE,
         t.REMARKS,
         t.QUANTITY,
         t.DEDUCTIBLE_AMOUNT,
         t.CREATED_TS,
         t.LIEN_FLAG,
         CASE WHEN t.STATUS_CODE = 'C' THEN 'CLOSED' ELSE 'OPEN' END AS STATE_TEXT
    FROM QNM.HULL_DEPOT t
   WHERE t.DEPOT_NO IS NOT NULL
;

GRANT SELECT ON QNM.V_HULL_DEPOT TO QNMREAD;
