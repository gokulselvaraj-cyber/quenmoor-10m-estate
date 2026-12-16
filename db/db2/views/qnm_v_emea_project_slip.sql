-- View QNM.V_EMEA_PROJECT_SLIP: read-only projection of emea project slip for the portal and reporting
CREATE VIEW QNM.V_EMEA_PROJECT_SLIP AS
  SELECT t.SLIP_NO,
         t.PROJECT_REF,
         t.CURRENCY_CODE,
         t.QUANTITY,
         t.PORT_OF_LOADING,
         t.CREATED_BY,
         t.LINE_COUNT,
         t.INSURED_NAME,
         CASE WHEN t.STATUS_CODE = 'C' THEN 'CLOSED' ELSE 'OPEN' END AS STATE_TEXT
    FROM QNM.EMEA_PROJECT_SLIP t
   WHERE t.CANCELLED_FLAG <> 'Y'
;

GRANT SELECT ON QNM.V_EMEA_PROJECT_SLIP TO QNMREAD;
