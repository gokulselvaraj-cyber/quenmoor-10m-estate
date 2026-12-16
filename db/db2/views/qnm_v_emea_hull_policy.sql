-- View QNM.V_EMEA_HULL_POLICY: read-only projection of emea hull policy for the portal and reporting
CREATE VIEW QNM.V_EMEA_HULL_POLICY AS
  SELECT t.POLICY_NO,
         t.HULL_REF,
         t.RATE_PCT,
         t.TAX_AMOUNT,
         t.NET_AMOUNT,
         t.INSURED_NAME,
         t.CREATED_TS,
         t.PORT_OF_DISCHARGE,
         CASE WHEN t.STATUS_CODE = 'C' THEN 'CLOSED' ELSE 'OPEN' END AS STATE_TEXT
    FROM QNM.EMEA_HULL_POLICY t
   WHERE t.POLICY_NO IS NOT NULL
;

GRANT SELECT ON QNM.V_EMEA_HULL_POLICY TO QNMREAD;
