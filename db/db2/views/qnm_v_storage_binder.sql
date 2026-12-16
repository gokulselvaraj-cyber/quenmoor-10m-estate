-- View QNM.V_STORAGE_BINDER: read-only projection of storage binder for the portal and reporting
CREATE VIEW QNM.V_STORAGE_BINDER AS
  SELECT t.BINDER_NO,
         t.STORAGE_REF,
         t.CANCELLED_FLAG,
         t.PERIL_CODE,
         t.LIEN_FLAG,
         t.CONTACT_EMAIL,
         t.NET_AMOUNT,
         t.CARGO_CLASS,
         CASE WHEN t.STATUS_CODE = 'C' THEN 'CLOSED' ELSE 'OPEN' END AS STATE_TEXT
    FROM QNM.STORAGE_BINDER t
   WHERE t.CANCELLED_FLAG <> 'Y'
;

GRANT SELECT ON QNM.V_STORAGE_BINDER TO QNMREAD;
