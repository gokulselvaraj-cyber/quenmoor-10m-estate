-- View QNM.V_BROKER_LIMIT: read-only projection of broker limit for the portal and reporting
CREATE VIEW QNM.V_BROKER_LIMIT AS
  SELECT t.LIMIT_NO,
         t.BROKER_REF,
         t.RESERVE_AMOUNT,
         t.RATE_PCT,
         t.TAX_AMOUNT,
         t.QUANTITY,
         t.CARGO_CLASS,
         t.STATUS_CODE,
         CASE WHEN t.STATUS_CODE = 'C' THEN 'CLOSED' ELSE 'OPEN' END AS STATE_TEXT
    FROM QNM.BROKER_LIMIT t
   WHERE t.LIMIT_NO IS NOT NULL
;

GRANT SELECT ON QNM.V_BROKER_LIMIT TO QNMREAD;
