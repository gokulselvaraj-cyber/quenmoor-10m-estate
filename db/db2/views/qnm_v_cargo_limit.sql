-- View QNM.V_CARGO_LIMIT: read-only projection of cargo limit for the portal and reporting
CREATE VIEW QNM.V_CARGO_LIMIT AS
  SELECT t.LIMIT_NO,
         t.CARGO_REF,
         t.COUNTRY_CODE,
         t.INSURED_NAME,
         t.LINE_COUNT,
         t.TAX_AMOUNT,
         t.CANCELLED_FLAG,
         t.STATUS_CODE,
         CASE WHEN t.STATUS_CODE = 'C' THEN 'CLOSED' ELSE 'OPEN' END AS STATE_TEXT
    FROM QNM.CARGO_LIMIT t
   WHERE t.CANCELLED_FLAG <> 'Y'
;

GRANT SELECT ON QNM.V_CARGO_LIMIT TO QNMREAD;
