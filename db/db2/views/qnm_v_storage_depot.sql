-- View QNM.V_STORAGE_DEPOT: read-only projection of storage depot for the portal and reporting
CREATE VIEW QNM.V_STORAGE_DEPOT AS
  SELECT t.DEPOT_NO,
         t.STORAGE_REF,
         t.SURVEYOR_REF,
         t.APPROVED_FLAG,
         t.VOYAGE_REF,
         t.RATE_PCT,
         t.TAX_AMOUNT,
         t.STATUS_CODE,
         CASE WHEN t.STATUS_CODE = 'C' THEN 'CLOSED' ELSE 'OPEN' END AS STATE_TEXT
    FROM QNM.STORAGE_DEPOT t
   WHERE t.CANCELLED_FLAG <> 'Y'
;

GRANT SELECT ON QNM.V_STORAGE_DEPOT TO QNMREAD;
