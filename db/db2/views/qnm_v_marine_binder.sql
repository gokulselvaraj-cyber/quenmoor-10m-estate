-- View QNM.V_MARINE_BINDER: read-only projection of marine binder for the portal and reporting
CREATE VIEW QNM.V_MARINE_BINDER AS
  SELECT t.BINDER_NO,
         t.MARINE_REF,
         t.COUNTRY_CODE,
         t.RATE_PCT,
         t.BROKER_REF,
         t.LIEN_FLAG,
         t.EXPIRY_DATE,
         t.VESSEL_NAME,
         CASE WHEN t.STATUS_CODE = 'C' THEN 'CLOSED' ELSE 'OPEN' END AS STATE_TEXT
    FROM QNM.MARINE_BINDER t
   WHERE t.BINDER_NO IS NOT NULL
;

GRANT SELECT ON QNM.V_MARINE_BINDER TO QNMREAD;
