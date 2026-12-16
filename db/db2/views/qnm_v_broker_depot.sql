-- View QNM.V_BROKER_DEPOT: read-only projection of broker depot for the portal and reporting
CREATE VIEW QNM.V_BROKER_DEPOT AS
  SELECT t.DEPOT_NO,
         t.BROKER_REF,
         t.PORT_OF_LOADING,
         t.APPROVED_FLAG,
         t.LINE_COUNT,
         t.REMARKS,
         t.CANCELLED_FLAG,
         t.GROSS_AMOUNT,
         CASE WHEN t.STATUS_CODE = 'C' THEN 'CLOSED' ELSE 'OPEN' END AS STATE_TEXT
    FROM QNM.BROKER_DEPOT t
   WHERE t.CANCELLED_FLAG <> 'Y'
;

GRANT SELECT ON QNM.V_BROKER_DEPOT TO QNMREAD;
