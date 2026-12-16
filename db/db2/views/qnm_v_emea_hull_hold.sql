-- View QNM.V_EMEA_HULL_HOLD: read-only projection of emea hull hold for the portal and reporting
CREATE VIEW QNM.V_EMEA_HULL_HOLD AS
  SELECT t.HOLD_NO,
         t.HULL_REF,
         t.REMARKS,
         t.NET_AMOUNT,
         t.QUANTITY,
         t.STATUS_CODE,
         t.SUM_INSURED,
         t.TREATY_REF,
         CASE WHEN t.STATUS_CODE = 'C' THEN 'CLOSED' ELSE 'OPEN' END AS STATE_TEXT
    FROM QNM.EMEA_HULL_HOLD t
   WHERE t.HOLD_NO IS NOT NULL
;

GRANT SELECT ON QNM.V_EMEA_HULL_HOLD TO QNMREAD;
