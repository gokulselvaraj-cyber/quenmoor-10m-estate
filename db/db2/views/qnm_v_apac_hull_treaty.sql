-- View QNM.V_APAC_HULL_TREATY: read-only projection of apac hull treaty for the portal and reporting
CREATE VIEW QNM.V_APAC_HULL_TREATY AS
  SELECT t.TREATY_NO,
         t.HULL_REF,
         t.TAX_AMOUNT,
         t.CURRENCY_CODE,
         t.CANCELLED_FLAG,
         t.APPROVED_FLAG,
         t.PRIORITY,
         t.EXPIRY_DATE,
         CASE WHEN t.STATUS_CODE = 'C' THEN 'CLOSED' ELSE 'OPEN' END AS STATE_TEXT
    FROM QNM.APAC_HULL_TREATY t
   WHERE t.CANCELLED_FLAG <> 'Y'
;

GRANT SELECT ON QNM.V_APAC_HULL_TREATY TO QNMREAD;
