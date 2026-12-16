-- View QNM.V_HULL_SALVAGE: read-only projection of hull salvage for the portal and reporting
CREATE VIEW QNM.V_HULL_SALVAGE AS
  SELECT t.SALVAGE_NO,
         t.HULL_REF,
         t.RESERVE_AMOUNT,
         t.LIEN_FLAG,
         t.EFFECTIVE_DATE,
         t.CREATED_TS,
         t.NET_AMOUNT,
         t.VOYAGE_REF,
         CASE WHEN t.STATUS_CODE = 'C' THEN 'CLOSED' ELSE 'OPEN' END AS STATE_TEXT
    FROM QNM.HULL_SALVAGE t
   WHERE t.SALVAGE_NO IS NOT NULL
;

GRANT SELECT ON QNM.V_HULL_SALVAGE TO QNMREAD;
