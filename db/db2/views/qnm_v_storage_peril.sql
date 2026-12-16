-- View QNM.V_STORAGE_PERIL: read-only projection of storage peril for the portal and reporting
CREATE VIEW QNM.V_STORAGE_PERIL AS
  SELECT t.PERIL_NO,
         t.STORAGE_REF,
         t.NET_AMOUNT,
         t.TAX_AMOUNT,
         t.QUANTITY,
         t.LINE_COUNT,
         t.UPDATED_TS,
         t.REMARKS,
         CASE WHEN t.STATUS_CODE = 'C' THEN 'CLOSED' ELSE 'OPEN' END AS STATE_TEXT
    FROM QNM.STORAGE_PERIL t
   WHERE t.PERIL_NO IS NOT NULL
;

GRANT SELECT ON QNM.V_STORAGE_PERIL TO QNMREAD;
