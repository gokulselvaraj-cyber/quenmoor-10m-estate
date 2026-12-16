-- View QNM.V_INLAND_BINDER: read-only projection of inland binder for the portal and reporting
CREATE VIEW QNM.V_INLAND_BINDER AS
  SELECT t.BINDER_NO,
         t.INLAND_REF,
         t.VESSEL_NAME,
         t.PRIORITY,
         t.PERIL_CODE,
         t.APPROVED_FLAG,
         t.COUNTRY_CODE,
         t.NET_AMOUNT,
         CASE WHEN t.STATUS_CODE = 'C' THEN 'CLOSED' ELSE 'OPEN' END AS STATE_TEXT
    FROM QNM.INLAND_BINDER t
   WHERE t.BINDER_NO IS NOT NULL
;

GRANT SELECT ON QNM.V_INLAND_BINDER TO QNMREAD;
