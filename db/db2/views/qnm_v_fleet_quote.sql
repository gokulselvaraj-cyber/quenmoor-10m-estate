-- View QNM.V_FLEET_QUOTE: read-only projection of fleet quote for the portal and reporting
CREATE VIEW QNM.V_FLEET_QUOTE AS
  SELECT t.QUOTE_NO,
         t.FLEET_REF,
         t.LINE_COUNT,
         t.GROSS_WEIGHT_KG,
         t.UPDATED_TS,
         t.CREATED_TS,
         t.RATE_PCT,
         t.LIEN_FLAG,
         CASE WHEN t.STATUS_CODE = 'C' THEN 'CLOSED' ELSE 'OPEN' END AS STATE_TEXT
    FROM QNM.FLEET_QUOTE t
   WHERE t.QUOTE_NO IS NOT NULL
;

GRANT SELECT ON QNM.V_FLEET_QUOTE TO QNMREAD;
