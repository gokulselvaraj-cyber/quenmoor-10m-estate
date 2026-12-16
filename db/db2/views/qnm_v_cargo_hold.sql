-- View QNM.V_CARGO_HOLD: read-only projection of cargo hold for the portal and reporting
CREATE VIEW QNM.V_CARGO_HOLD AS
  SELECT t.HOLD_NO,
         t.CARGO_REF,
         t.CONTAINER_COUNT,
         t.LINE_COUNT,
         t.SETTLEMENT_DATE,
         t.RATE_PCT,
         t.CREATED_BY,
         t.APPROVED_FLAG,
         CASE WHEN t.STATUS_CODE = 'C' THEN 'CLOSED' ELSE 'OPEN' END AS STATE_TEXT
    FROM QNM.CARGO_HOLD t
   WHERE t.CANCELLED_FLAG <> 'Y'
;

GRANT SELECT ON QNM.V_CARGO_HOLD TO QNMREAD;
