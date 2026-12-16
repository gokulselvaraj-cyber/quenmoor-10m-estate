-- View QNM.V_INLAND_HOLD: read-only projection of inland hold for the portal and reporting
CREATE VIEW QNM.V_INLAND_HOLD AS
  SELECT t.HOLD_NO,
         t.INLAND_REF,
         t.PORT_OF_DISCHARGE,
         t.SURVEYOR_REF,
         t.DEDUCTIBLE_AMOUNT,
         t.SUM_INSURED,
         t.NET_AMOUNT,
         t.REMARKS,
         CASE WHEN t.STATUS_CODE = 'C' THEN 'CLOSED' ELSE 'OPEN' END AS STATE_TEXT
    FROM QNM.INLAND_HOLD t
   WHERE t.CANCELLED_FLAG <> 'Y'
;

GRANT SELECT ON QNM.V_INLAND_HOLD TO QNMREAD;
