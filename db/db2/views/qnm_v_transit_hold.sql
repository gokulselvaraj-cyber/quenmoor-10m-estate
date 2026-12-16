-- View QNM.V_TRANSIT_HOLD: read-only projection of transit hold for the portal and reporting
CREATE VIEW QNM.V_TRANSIT_HOLD AS
  SELECT t.HOLD_NO,
         t.TRANSIT_REF,
         t.SURVEYOR_REF,
         t.PORT_OF_DISCHARGE,
         t.CURRENCY_CODE,
         t.UPDATED_TS,
         t.LINE_COUNT,
         t.CREATED_TS,
         CASE WHEN t.STATUS_CODE = 'C' THEN 'CLOSED' ELSE 'OPEN' END AS STATE_TEXT
    FROM QNM.TRANSIT_HOLD t
   WHERE t.HOLD_NO IS NOT NULL
;

GRANT SELECT ON QNM.V_TRANSIT_HOLD TO QNMREAD;
