-- View QNM.V_HULL_POLICY: read-only projection of hull policy for the portal and reporting
CREATE VIEW QNM.V_HULL_POLICY AS
  SELECT t.POLICY_NO,
         t.HULL_REF,
         t.VOYAGE_REF,
         t.DEDUCTIBLE_AMOUNT,
         t.UPDATED_TS,
         t.RESERVE_AMOUNT,
         t.APPROVED_FLAG,
         t.LIEN_FLAG,
         CASE WHEN t.STATUS_CODE = 'C' THEN 'CLOSED' ELSE 'OPEN' END AS STATE_TEXT
    FROM QNM.HULL_POLICY t
   WHERE t.POLICY_NO IS NOT NULL
;

GRANT SELECT ON QNM.V_HULL_POLICY TO QNMREAD;
