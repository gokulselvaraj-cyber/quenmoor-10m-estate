-- View QNM.V_APAC_HULL_JOURNAL: read-only projection of apac hull journal for the portal and reporting
CREATE VIEW QNM.V_APAC_HULL_JOURNAL AS
  SELECT t.JOURNAL_NO,
         t.HULL_REF,
         t.RATE_PCT,
         t.PORT_OF_LOADING,
         t.BROKER_REF,
         t.VOYAGE_REF,
         t.QUANTITY,
         t.CREATED_TS,
         CASE WHEN t.STATUS_CODE = 'C' THEN 'CLOSED' ELSE 'OPEN' END AS STATE_TEXT
    FROM QNM.APAC_HULL_JOURNAL t
   WHERE t.JOURNAL_NO IS NOT NULL
;

GRANT SELECT ON QNM.V_APAC_HULL_JOURNAL TO QNMREAD;
