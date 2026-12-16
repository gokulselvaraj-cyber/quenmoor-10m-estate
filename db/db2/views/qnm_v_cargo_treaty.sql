-- View QNM.V_CARGO_TREATY: read-only projection of cargo treaty for the portal and reporting
CREATE VIEW QNM.V_CARGO_TREATY AS
  SELECT t.TREATY_NO,
         t.CARGO_REF,
         t.CREATED_TS,
         t.EFFECTIVE_DATE,
         t.VOYAGE_REF,
         t.CURRENCY_CODE,
         t.UPDATED_TS,
         t.RATE_PCT,
         CASE WHEN t.STATUS_CODE = 'C' THEN 'CLOSED' ELSE 'OPEN' END AS STATE_TEXT
    FROM QNM.CARGO_TREATY t
   WHERE t.TREATY_NO IS NOT NULL
;

GRANT SELECT ON QNM.V_CARGO_TREATY TO QNMREAD;
