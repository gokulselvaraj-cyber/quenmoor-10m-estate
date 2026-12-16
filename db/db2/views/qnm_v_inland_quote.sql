-- View QNM.V_INLAND_QUOTE: read-only projection of inland quote for the portal and reporting
CREATE VIEW QNM.V_INLAND_QUOTE AS
  SELECT t.QUOTE_NO,
         t.INLAND_REF,
         t.DEDUCTIBLE_AMOUNT,
         t.RATE_PCT,
         t.TREATY_REF,
         t.SURVEYOR_REF,
         t.SUM_INSURED,
         t.LIEN_FLAG,
         CASE WHEN t.STATUS_CODE = 'C' THEN 'CLOSED' ELSE 'OPEN' END AS STATE_TEXT
    FROM QNM.INLAND_QUOTE t
   WHERE t.QUOTE_NO IS NOT NULL
;

GRANT SELECT ON QNM.V_INLAND_QUOTE TO QNMREAD;
