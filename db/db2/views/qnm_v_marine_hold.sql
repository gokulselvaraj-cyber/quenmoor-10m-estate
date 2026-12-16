-- View QNM.V_MARINE_HOLD: read-only projection of marine hold for the portal and reporting
CREATE VIEW QNM.V_MARINE_HOLD AS
  SELECT t.HOLD_NO,
         t.MARINE_REF,
         t.PERIL_CODE,
         t.SURVEYOR_REF,
         t.CANCELLED_FLAG,
         t.PORT_OF_DISCHARGE,
         t.RATE_PCT,
         t.SETTLEMENT_DATE,
         CASE WHEN t.STATUS_CODE = 'C' THEN 'CLOSED' ELSE 'OPEN' END AS STATE_TEXT
    FROM QNM.MARINE_HOLD t
   WHERE t.CANCELLED_FLAG <> 'Y'
;

GRANT SELECT ON QNM.V_MARINE_HOLD TO QNMREAD;
