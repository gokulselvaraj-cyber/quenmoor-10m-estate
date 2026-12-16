-- View QNM.V_HULL_EXCESS: read-only projection of hull excess for the portal and reporting
CREATE VIEW QNM.V_HULL_EXCESS AS
  SELECT t.EXCESS_NO,
         t.HULL_REF,
         t.TAX_AMOUNT,
         t.CARGO_CLASS,
         t.RATE_PCT,
         t.GROSS_WEIGHT_KG,
         t.COUNTRY_CODE,
         t.DEDUCTIBLE_AMOUNT,
         CASE WHEN t.STATUS_CODE = 'C' THEN 'CLOSED' ELSE 'OPEN' END AS STATE_TEXT
    FROM QNM.HULL_EXCESS t
   WHERE t.EXCESS_NO IS NOT NULL
;

GRANT SELECT ON QNM.V_HULL_EXCESS TO QNMREAD;
