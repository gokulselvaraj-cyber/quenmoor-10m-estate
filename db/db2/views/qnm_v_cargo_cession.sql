-- View QNM.V_CARGO_CESSION: read-only projection of cargo cession for the portal and reporting
CREATE VIEW QNM.V_CARGO_CESSION AS
  SELECT t.CESSION_NO,
         t.CARGO_REF,
         t.PRIORITY,
         t.COUNTRY_CODE,
         t.TREATY_REF,
         t.QUANTITY,
         t.NET_AMOUNT,
         t.RATE_PCT,
         CASE WHEN t.STATUS_CODE = 'C' THEN 'CLOSED' ELSE 'OPEN' END AS STATE_TEXT
    FROM QNM.CARGO_CESSION t
   WHERE t.CESSION_NO IS NOT NULL
;

GRANT SELECT ON QNM.V_CARGO_CESSION TO QNMREAD;
