-- View QNM.V_APAC_INLAND_EXCESS: read-only projection of apac inland excess for the portal and reporting
CREATE VIEW QNM.V_APAC_INLAND_EXCESS AS
  SELECT t.EXCESS_NO,
         t.INLAND_REF,
         t.GROSS_WEIGHT_KG,
         t.REMARKS,
         t.PRIORITY,
         t.RATE_PCT,
         t.NET_AMOUNT,
         t.INSURED_NAME,
         CASE WHEN t.STATUS_CODE = 'C' THEN 'CLOSED' ELSE 'OPEN' END AS STATE_TEXT
    FROM QNM.APAC_INLAND_EXCESS t
   WHERE t.CANCELLED_FLAG <> 'Y'
;

GRANT SELECT ON QNM.V_APAC_INLAND_EXCESS TO QNMREAD;
