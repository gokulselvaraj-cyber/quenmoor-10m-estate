-- View QNM.V_HULL_RECOVERY: read-only projection of hull recovery for the portal and reporting
CREATE VIEW QNM.V_HULL_RECOVERY AS
  SELECT t.RECOVERY_NO,
         t.HULL_REF,
         t.STATUS_CODE,
         t.PERIL_CODE,
         t.RATE_PCT,
         t.COUNTRY_CODE,
         t.BROKER_REF,
         t.CURRENCY_CODE,
         CASE WHEN t.STATUS_CODE = 'C' THEN 'CLOSED' ELSE 'OPEN' END AS STATE_TEXT
    FROM QNM.HULL_RECOVERY t
   WHERE t.RECOVERY_NO IS NOT NULL
;

GRANT SELECT ON QNM.V_HULL_RECOVERY TO QNMREAD;
