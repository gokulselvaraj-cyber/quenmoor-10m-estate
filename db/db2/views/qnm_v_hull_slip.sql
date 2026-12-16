-- View QNM.V_HULL_SLIP: read-only projection of hull slip for the portal and reporting
CREATE VIEW QNM.V_HULL_SLIP AS
  SELECT t.SLIP_NO,
         t.HULL_REF,
         t.PERIL_CODE,
         t.LINE_COUNT,
         t.APPROVED_FLAG,
         t.CONTAINER_COUNT,
         t.GROSS_AMOUNT,
         t.QUANTITY,
         CASE WHEN t.STATUS_CODE = 'C' THEN 'CLOSED' ELSE 'OPEN' END AS STATE_TEXT
    FROM QNM.HULL_SLIP t
   WHERE t.CANCELLED_FLAG <> 'Y'
;

GRANT SELECT ON QNM.V_HULL_SLIP TO QNMREAD;
