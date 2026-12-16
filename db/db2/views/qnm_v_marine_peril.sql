-- View QNM.V_MARINE_PERIL: read-only projection of marine peril for the portal and reporting
CREATE VIEW QNM.V_MARINE_PERIL AS
  SELECT t.PERIL_NO,
         t.MARINE_REF,
         t.RATE_PCT,
         t.SETTLEMENT_DATE,
         t.VESSEL_NAME,
         t.LINE_COUNT,
         t.NET_AMOUNT,
         t.PRIORITY,
         CASE WHEN t.STATUS_CODE = 'C' THEN 'CLOSED' ELSE 'OPEN' END AS STATE_TEXT
    FROM QNM.MARINE_PERIL t
   WHERE t.PERIL_NO IS NOT NULL
;

GRANT SELECT ON QNM.V_MARINE_PERIL TO QNMREAD;
