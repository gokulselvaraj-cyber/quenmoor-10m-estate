-- View QNM.V_HULL_HOLD: read-only projection of hull hold for the portal and reporting
CREATE VIEW QNM.V_HULL_HOLD AS
  SELECT t.HOLD_NO,
         t.HULL_REF,
         t.CONTACT_EMAIL,
         t.SETTLEMENT_DATE,
         t.REMARKS,
         t.SURVEYOR_REF,
         t.PRIORITY,
         t.LINE_COUNT,
         CASE WHEN t.STATUS_CODE = 'C' THEN 'CLOSED' ELSE 'OPEN' END AS STATE_TEXT
    FROM QNM.HULL_HOLD t
   WHERE t.HOLD_NO IS NOT NULL
;

GRANT SELECT ON QNM.V_HULL_HOLD TO QNMREAD;
