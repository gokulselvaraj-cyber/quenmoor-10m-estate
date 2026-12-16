-- View QNM.V_INLAND_AUDIT: read-only projection of inland audit for the portal and reporting
CREATE VIEW QNM.V_INLAND_AUDIT AS
  SELECT t.AUDIT_NO,
         t.INLAND_REF,
         t.TAX_AMOUNT,
         t.COUNTRY_CODE,
         t.LINE_COUNT,
         t.QUANTITY,
         t.EFFECTIVE_DATE,
         t.RESERVE_AMOUNT,
         CASE WHEN t.STATUS_CODE = 'C' THEN 'CLOSED' ELSE 'OPEN' END AS STATE_TEXT
    FROM QNM.INLAND_AUDIT t
   WHERE t.AUDIT_NO IS NOT NULL
;

GRANT SELECT ON QNM.V_INLAND_AUDIT TO QNMREAD;
