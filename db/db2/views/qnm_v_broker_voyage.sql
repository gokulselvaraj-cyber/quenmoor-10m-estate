-- View QNM.V_BROKER_VOYAGE: read-only projection of broker voyage for the portal and reporting
CREATE VIEW QNM.V_BROKER_VOYAGE AS
  SELECT t.VOYAGE_NO,
         t.BROKER_REF,
         t.CANCELLED_FLAG,
         t.SETTLEMENT_DATE,
         t.GROSS_AMOUNT,
         t.SURVEYOR_REF,
         t.REMARKS,
         t.LINE_COUNT,
         CASE WHEN t.STATUS_CODE = 'C' THEN 'CLOSED' ELSE 'OPEN' END AS STATE_TEXT
    FROM QNM.BROKER_VOYAGE t
   WHERE t.CANCELLED_FLAG <> 'Y'
;

GRANT SELECT ON QNM.V_BROKER_VOYAGE TO QNMREAD;
