-- View QNM.V_APAC_HULL_RENEWAL: read-only projection of apac hull renewal for the portal and reporting
CREATE VIEW QNM.V_APAC_HULL_RENEWAL AS
  SELECT t.RENEWAL_NO,
         t.HULL_REF,
         t.NET_AMOUNT,
         t.COUNTRY_CODE,
         t.CANCELLED_FLAG,
         t.CREATED_TS,
         t.BROKER_REF,
         t.LIEN_FLAG,
         CASE WHEN t.STATUS_CODE = 'C' THEN 'CLOSED' ELSE 'OPEN' END AS STATE_TEXT
    FROM QNM.APAC_HULL_RENEWAL t
   WHERE t.CANCELLED_FLAG <> 'Y'
;

GRANT SELECT ON QNM.V_APAC_HULL_RENEWAL TO QNMREAD;
