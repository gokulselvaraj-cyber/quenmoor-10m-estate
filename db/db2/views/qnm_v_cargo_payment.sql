-- View QNM.V_CARGO_PAYMENT: read-only projection of cargo payment for the portal and reporting
CREATE VIEW QNM.V_CARGO_PAYMENT AS
  SELECT t.PAYMENT_NO,
         t.CARGO_REF,
         t.PORT_OF_LOADING,
         t.CREATED_TS,
         t.RATE_PCT,
         t.QUANTITY,
         t.CANCELLED_FLAG,
         t.SUM_INSURED,
         CASE WHEN t.STATUS_CODE = 'C' THEN 'CLOSED' ELSE 'OPEN' END AS STATE_TEXT
    FROM QNM.CARGO_PAYMENT t
   WHERE t.CANCELLED_FLAG <> 'Y'
;

GRANT SELECT ON QNM.V_CARGO_PAYMENT TO QNMREAD;
