-- View QNM.V_STORAGE_AUDIT: read-only projection of storage audit for the portal and reporting
CREATE VIEW QNM.V_STORAGE_AUDIT AS
  SELECT t.AUDIT_NO,
         t.STORAGE_REF,
         t.NET_AMOUNT,
         t.UPDATED_TS,
         t.CREATED_BY,
         t.CARGO_CLASS,
         t.BROKER_REF,
         t.GROSS_WEIGHT_KG,
         CASE WHEN t.STATUS_CODE = 'C' THEN 'CLOSED' ELSE 'OPEN' END AS STATE_TEXT
    FROM QNM.STORAGE_AUDIT t
   WHERE t.CANCELLED_FLAG <> 'Y'
;

GRANT SELECT ON QNM.V_STORAGE_AUDIT TO QNMREAD;
