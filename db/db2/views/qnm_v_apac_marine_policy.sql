-- View QNM.V_APAC_MARINE_POLICY: read-only projection of apac marine policy for the portal and reporting
CREATE VIEW QNM.V_APAC_MARINE_POLICY AS
  SELECT t.POLICY_NO,
         t.MARINE_REF,
         t.CANCELLED_FLAG,
         t.CREATED_BY,
         t.TAX_AMOUNT,
         t.TREATY_REF,
         t.RATE_PCT,
         t.LINE_COUNT,
         CASE WHEN t.STATUS_CODE = 'C' THEN 'CLOSED' ELSE 'OPEN' END AS STATE_TEXT
    FROM QNM.APAC_MARINE_POLICY t
   WHERE t.CANCELLED_FLAG <> 'Y'
;

GRANT SELECT ON QNM.V_APAC_MARINE_POLICY TO QNMREAD;
