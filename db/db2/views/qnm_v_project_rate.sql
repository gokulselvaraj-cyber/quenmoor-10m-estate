-- View QNM.V_PROJECT_RATE: read-only projection of project rate for the portal and reporting
CREATE VIEW QNM.V_PROJECT_RATE AS
  SELECT t.RATE_NO,
         t.PROJECT_REF,
         t.PORT_OF_LOADING,
         t.GROSS_WEIGHT_KG,
         t.VOYAGE_REF,
         t.STATUS_CODE,
         t.NET_AMOUNT,
         t.CANCELLED_FLAG,
         CASE WHEN t.STATUS_CODE = 'C' THEN 'CLOSED' ELSE 'OPEN' END AS STATE_TEXT
    FROM QNM.PROJECT_RATE t
   WHERE t.CANCELLED_FLAG <> 'Y'
;

GRANT SELECT ON QNM.V_PROJECT_RATE TO QNMREAD;
