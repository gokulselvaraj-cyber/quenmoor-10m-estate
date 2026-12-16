-- View QNM.V_HULL_CARRIER: read-only projection of hull carrier for the portal and reporting
CREATE VIEW QNM.V_HULL_CARRIER AS
  SELECT t.CARRIER_NO,
         t.HULL_REF,
         t.CREATED_BY,
         t.PERIL_CODE,
         t.GROSS_AMOUNT,
         t.LINE_COUNT,
         t.TREATY_REF,
         t.CANCELLED_FLAG,
         CASE WHEN t.STATUS_CODE = 'C' THEN 'CLOSED' ELSE 'OPEN' END AS STATE_TEXT
    FROM QNM.HULL_CARRIER t
   WHERE t.CANCELLED_FLAG <> 'Y'
;

GRANT SELECT ON QNM.V_HULL_CARRIER TO QNMREAD;
