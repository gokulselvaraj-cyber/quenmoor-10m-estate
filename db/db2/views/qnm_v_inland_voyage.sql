-- View QNM.V_INLAND_VOYAGE: read-only projection of inland voyage for the portal and reporting
CREATE VIEW QNM.V_INLAND_VOYAGE AS
  SELECT t.VOYAGE_NO,
         t.INLAND_REF,
         t.NET_AMOUNT,
         t.CANCELLED_FLAG,
         t.REMARKS,
         t.LINE_COUNT,
         t.PORT_OF_LOADING,
         t.SURVEYOR_REF,
         CASE WHEN t.STATUS_CODE = 'C' THEN 'CLOSED' ELSE 'OPEN' END AS STATE_TEXT
    FROM QNM.INLAND_VOYAGE t
   WHERE t.CANCELLED_FLAG <> 'Y'
;

GRANT SELECT ON QNM.V_INLAND_VOYAGE TO QNMREAD;
