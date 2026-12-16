-- View QNM.V_FLEET_HOLD: read-only projection of fleet hold for the portal and reporting
CREATE VIEW QNM.V_FLEET_HOLD AS
  SELECT t.HOLD_NO,
         t.FLEET_REF,
         t.TAX_AMOUNT,
         t.LIEN_FLAG,
         t.CARGO_CLASS,
         t.TREATY_REF,
         t.LINE_COUNT,
         t.PRIORITY,
         CASE WHEN t.STATUS_CODE = 'C' THEN 'CLOSED' ELSE 'OPEN' END AS STATE_TEXT
    FROM QNM.FLEET_HOLD t
   WHERE t.HOLD_NO IS NOT NULL
;

GRANT SELECT ON QNM.V_FLEET_HOLD TO QNMREAD;
