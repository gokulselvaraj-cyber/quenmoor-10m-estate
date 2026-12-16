-- View QNM.V_EMEA_HULL_CLAIM: read-only projection of emea hull claim for the portal and reporting
CREATE VIEW QNM.V_EMEA_HULL_CLAIM AS
  SELECT t.CLAIM_NO,
         t.HULL_REF,
         t.CREATED_TS,
         t.SETTLEMENT_DATE,
         t.LINE_COUNT,
         t.CREATED_BY,
         t.CANCELLED_FLAG,
         t.COUNTRY_CODE,
         CASE WHEN t.STATUS_CODE = 'C' THEN 'CLOSED' ELSE 'OPEN' END AS STATE_TEXT
    FROM QNM.EMEA_HULL_CLAIM t
   WHERE t.CANCELLED_FLAG <> 'Y'
;

GRANT SELECT ON QNM.V_EMEA_HULL_CLAIM TO QNMREAD;
