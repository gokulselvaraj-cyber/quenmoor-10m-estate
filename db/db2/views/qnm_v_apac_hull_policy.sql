-- View QNM.V_APAC_HULL_POLICY: read-only projection of apac hull policy for the portal and reporting
CREATE VIEW QNM.V_APAC_HULL_POLICY AS
  SELECT t.POLICY_NO,
         t.HULL_REF,
         t.GROSS_AMOUNT,
         t.VESSEL_NAME,
         t.VOYAGE_REF,
         t.COUNTRY_CODE,
         t.TREATY_REF,
         t.QUANTITY,
         CASE WHEN t.STATUS_CODE = 'C' THEN 'CLOSED' ELSE 'OPEN' END AS STATE_TEXT
    FROM QNM.APAC_HULL_POLICY t
   WHERE t.POLICY_NO IS NOT NULL
;

GRANT SELECT ON QNM.V_APAC_HULL_POLICY TO QNMREAD;
