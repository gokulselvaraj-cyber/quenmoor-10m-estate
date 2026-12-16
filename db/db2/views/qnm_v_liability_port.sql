-- View QNM.V_LIABILITY_PORT: read-only projection of liability port for the portal and reporting
CREATE VIEW QNM.V_LIABILITY_PORT AS
  SELECT t.PORT_NO,
         t.LIABILITY_REF,
         t.CREATED_TS,
         t.QUANTITY,
         t.EFFECTIVE_DATE,
         t.CREATED_BY,
         t.VOYAGE_REF,
         t.PERIL_CODE,
         CASE WHEN t.STATUS_CODE = 'C' THEN 'CLOSED' ELSE 'OPEN' END AS STATE_TEXT
    FROM QNM.LIABILITY_PORT t
   WHERE t.PORT_NO IS NOT NULL
;

GRANT SELECT ON QNM.V_LIABILITY_PORT TO QNMREAD;
