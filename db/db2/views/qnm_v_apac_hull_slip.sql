-- View QNM.V_APAC_HULL_SLIP: read-only projection of apac hull slip for the portal and reporting
CREATE VIEW QNM.V_APAC_HULL_SLIP AS
  SELECT t.SLIP_NO,
         t.HULL_REF,
         t.TREATY_REF,
         t.CURRENCY_CODE,
         t.NET_AMOUNT,
         t.DEDUCTIBLE_AMOUNT,
         t.PERIL_CODE,
         t.VESSEL_NAME,
         CASE WHEN t.STATUS_CODE = 'C' THEN 'CLOSED' ELSE 'OPEN' END AS STATE_TEXT
    FROM QNM.APAC_HULL_SLIP t
   WHERE t.SLIP_NO IS NOT NULL
;

GRANT SELECT ON QNM.V_APAC_HULL_SLIP TO QNMREAD;
