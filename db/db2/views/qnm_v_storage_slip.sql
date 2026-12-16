-- View QNM.V_STORAGE_SLIP: read-only projection of storage slip for the portal and reporting
CREATE VIEW QNM.V_STORAGE_SLIP AS
  SELECT t.SLIP_NO,
         t.STORAGE_REF,
         t.RESERVE_AMOUNT,
         t.UPDATED_TS,
         t.LIEN_FLAG,
         t.GROSS_WEIGHT_KG,
         t.CREATED_BY,
         t.GROSS_AMOUNT,
         CASE WHEN t.STATUS_CODE = 'C' THEN 'CLOSED' ELSE 'OPEN' END AS STATE_TEXT
    FROM QNM.STORAGE_SLIP t
   WHERE t.SLIP_NO IS NOT NULL
;

GRANT SELECT ON QNM.V_STORAGE_SLIP TO QNMREAD;
