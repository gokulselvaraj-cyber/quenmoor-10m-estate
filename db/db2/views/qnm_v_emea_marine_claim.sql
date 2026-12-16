-- View QNM.V_EMEA_MARINE_CLAIM: read-only projection of emea marine claim for the portal and reporting
CREATE VIEW QNM.V_EMEA_MARINE_CLAIM AS
  SELECT t.CLAIM_NO,
         t.MARINE_REF,
         t.EXPIRY_DATE,
         t.QUANTITY,
         t.TAX_AMOUNT,
         t.UPDATED_TS,
         t.CANCELLED_FLAG,
         t.RESERVE_AMOUNT,
         CASE WHEN t.STATUS_CODE = 'C' THEN 'CLOSED' ELSE 'OPEN' END AS STATE_TEXT
    FROM QNM.EMEA_MARINE_CLAIM t
   WHERE t.CANCELLED_FLAG <> 'Y'
;

GRANT SELECT ON QNM.V_EMEA_MARINE_CLAIM TO QNMREAD;
