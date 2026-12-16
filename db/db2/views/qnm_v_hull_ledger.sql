-- View QNM.V_HULL_LEDGER: read-only projection of hull ledger for the portal and reporting
CREATE VIEW QNM.V_HULL_LEDGER AS
  SELECT t.LEDGER_NO,
         t.HULL_REF,
         t.REMARKS,
         t.SUM_INSURED,
         t.PORT_OF_LOADING,
         t.NET_AMOUNT,
         t.CANCELLED_FLAG,
         t.LINE_COUNT,
         CASE WHEN t.STATUS_CODE = 'C' THEN 'CLOSED' ELSE 'OPEN' END AS STATE_TEXT
    FROM QNM.HULL_LEDGER t
   WHERE t.CANCELLED_FLAG <> 'Y'
;

GRANT SELECT ON QNM.V_HULL_LEDGER TO QNMREAD;
