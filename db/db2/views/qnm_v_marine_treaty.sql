-- View QNM.V_MARINE_TREATY: read-only projection of marine treaty for the portal and reporting
CREATE VIEW QNM.V_MARINE_TREATY AS
  SELECT t.TREATY_NO,
         t.MARINE_REF,
         t.REMARKS,
         t.PRIORITY,
         t.NET_AMOUNT,
         t.SUM_INSURED,
         t.CREATED_TS,
         t.VOYAGE_REF,
         CASE WHEN t.STATUS_CODE = 'C' THEN 'CLOSED' ELSE 'OPEN' END AS STATE_TEXT
    FROM QNM.MARINE_TREATY t
   WHERE t.TREATY_NO IS NOT NULL
;

GRANT SELECT ON QNM.V_MARINE_TREATY TO QNMREAD;
