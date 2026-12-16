-- View QNM.V_MARINE_POLICY: read-only projection of marine policy for the portal and reporting
CREATE VIEW QNM.V_MARINE_POLICY AS
  SELECT t.POLICY_NO,
         t.MARINE_REF,
         t.INSURED_NAME,
         t.VESSEL_NAME,
         t.PORT_OF_LOADING,
         t.NET_AMOUNT,
         t.VOYAGE_REF,
         t.LINE_COUNT,
         CASE WHEN t.STATUS_CODE = 'C' THEN 'CLOSED' ELSE 'OPEN' END AS STATE_TEXT
    FROM QNM.MARINE_POLICY t
   WHERE t.POLICY_NO IS NOT NULL
;

GRANT SELECT ON QNM.V_MARINE_POLICY TO QNMREAD;
