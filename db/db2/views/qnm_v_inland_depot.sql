-- View QNM.V_INLAND_DEPOT: read-only projection of inland depot for the portal and reporting
CREATE VIEW QNM.V_INLAND_DEPOT AS
  SELECT t.DEPOT_NO,
         t.INLAND_REF,
         t.GROSS_WEIGHT_KG,
         t.GROSS_AMOUNT,
         t.COUNTRY_CODE,
         t.TAX_AMOUNT,
         t.SURVEYOR_REF,
         t.CREATED_BY,
         CASE WHEN t.STATUS_CODE = 'C' THEN 'CLOSED' ELSE 'OPEN' END AS STATE_TEXT
    FROM QNM.INLAND_DEPOT t
   WHERE t.DEPOT_NO IS NOT NULL
;

GRANT SELECT ON QNM.V_INLAND_DEPOT TO QNMREAD;
