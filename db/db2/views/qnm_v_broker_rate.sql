-- View QNM.V_BROKER_RATE: read-only projection of broker rate for the portal and reporting
CREATE VIEW QNM.V_BROKER_RATE AS
  SELECT t.RATE_NO,
         t.BROKER_REF,
         t.SURVEYOR_REF,
         t.CANCELLED_FLAG,
         t.UPDATED_TS,
         t.LINE_COUNT,
         t.DEDUCTIBLE_AMOUNT,
         t.EFFECTIVE_DATE,
         CASE WHEN t.STATUS_CODE = 'C' THEN 'CLOSED' ELSE 'OPEN' END AS STATE_TEXT
    FROM QNM.BROKER_RATE t
   WHERE t.CANCELLED_FLAG <> 'Y'
;

GRANT SELECT ON QNM.V_BROKER_RATE TO QNMREAD;
