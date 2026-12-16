-- View QNM.V_HULL_MANIFEST: read-only projection of hull manifest for the portal and reporting
CREATE VIEW QNM.V_HULL_MANIFEST AS
  SELECT t.MANIFEST_NO,
         t.HULL_REF,
         t.STATUS_CODE,
         t.TAX_AMOUNT,
         t.QUANTITY,
         t.GROSS_AMOUNT,
         t.CANCELLED_FLAG,
         t.SUM_INSURED,
         CASE WHEN t.STATUS_CODE = 'C' THEN 'CLOSED' ELSE 'OPEN' END AS STATE_TEXT
    FROM QNM.HULL_MANIFEST t
   WHERE t.CANCELLED_FLAG <> 'Y'
;

GRANT SELECT ON QNM.V_HULL_MANIFEST TO QNMREAD;
