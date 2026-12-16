-- View QNM.V_APAC_INLAND_RATE: read-only projection of apac inland rate for the portal and reporting
CREATE VIEW QNM.V_APAC_INLAND_RATE AS
  SELECT t.RATE_NO,
         t.INLAND_REF,
         t.EFFECTIVE_DATE,
         t.COUNTRY_CODE,
         t.LIEN_FLAG,
         t.RATE_PCT,
         t.VOYAGE_REF,
         t.CANCELLED_FLAG,
         CASE WHEN t.STATUS_CODE = 'C' THEN 'CLOSED' ELSE 'OPEN' END AS STATE_TEXT
    FROM QNM.APAC_INLAND_RATE t
   WHERE t.CANCELLED_FLAG <> 'Y'
;

GRANT SELECT ON QNM.V_APAC_INLAND_RATE TO QNMREAD;
