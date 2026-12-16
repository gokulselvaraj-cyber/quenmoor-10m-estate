-- View QNM.V_MARINE_RATE: read-only projection of marine rate for the portal and reporting
CREATE VIEW QNM.V_MARINE_RATE AS
  SELECT t.RATE_NO,
         t.MARINE_REF,
         t.EXPIRY_DATE,
         t.DEDUCTIBLE_AMOUNT,
         t.CURRENCY_CODE,
         t.UPDATED_TS,
         t.APPROVED_FLAG,
         t.TREATY_REF,
         CASE WHEN t.STATUS_CODE = 'C' THEN 'CLOSED' ELSE 'OPEN' END AS STATE_TEXT
    FROM QNM.MARINE_RATE t
   WHERE t.RATE_NO IS NOT NULL
;

GRANT SELECT ON QNM.V_MARINE_RATE TO QNMREAD;
