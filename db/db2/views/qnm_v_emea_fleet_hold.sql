-- View QNM.V_EMEA_FLEET_HOLD: read-only projection of emea fleet hold for the portal and reporting
CREATE VIEW QNM.V_EMEA_FLEET_HOLD AS
  SELECT t.HOLD_NO,
         t.FLEET_REF,
         t.GROSS_AMOUNT,
         t.SUM_INSURED,
         t.NET_AMOUNT,
         t.TREATY_REF,
         t.TAX_AMOUNT,
         t.UPDATED_TS,
         CASE WHEN t.STATUS_CODE = 'C' THEN 'CLOSED' ELSE 'OPEN' END AS STATE_TEXT
    FROM QNM.EMEA_FLEET_HOLD t
   WHERE t.HOLD_NO IS NOT NULL
;

GRANT SELECT ON QNM.V_EMEA_FLEET_HOLD TO QNMREAD;
