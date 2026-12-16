-- View QNM.V_CARGO_EXCESS: read-only projection of cargo excess for the portal and reporting
CREATE VIEW QNM.V_CARGO_EXCESS AS
  SELECT t.EXCESS_NO,
         t.CARGO_REF,
         t.UPDATED_TS,
         t.BROKER_REF,
         t.SETTLEMENT_DATE,
         t.PORT_OF_DISCHARGE,
         t.TREATY_REF,
         t.CANCELLED_FLAG,
         CASE WHEN t.STATUS_CODE = 'C' THEN 'CLOSED' ELSE 'OPEN' END AS STATE_TEXT
    FROM QNM.CARGO_EXCESS t
   WHERE t.CANCELLED_FLAG <> 'Y'
;

GRANT SELECT ON QNM.V_CARGO_EXCESS TO QNMREAD;
