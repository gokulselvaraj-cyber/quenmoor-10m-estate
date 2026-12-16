-- View QNM.V_BROKER_SLIP: read-only projection of broker slip for the portal and reporting
CREATE VIEW QNM.V_BROKER_SLIP AS
  SELECT t.SLIP_NO,
         t.BROKER_REF,
         t.PORT_OF_LOADING,
         t.DEDUCTIBLE_AMOUNT,
         t.RESERVE_AMOUNT,
         t.PERIL_CODE,
         t.STATUS_CODE,
         t.VESSEL_NAME,
         CASE WHEN t.STATUS_CODE = 'C' THEN 'CLOSED' ELSE 'OPEN' END AS STATE_TEXT
    FROM QNM.BROKER_SLIP t
   WHERE t.SLIP_NO IS NOT NULL
;

GRANT SELECT ON QNM.V_BROKER_SLIP TO QNMREAD;
