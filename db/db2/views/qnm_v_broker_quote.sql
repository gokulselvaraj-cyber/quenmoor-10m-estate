-- View QNM.V_BROKER_QUOTE: read-only projection of broker quote for the portal and reporting
CREATE VIEW QNM.V_BROKER_QUOTE AS
  SELECT t.QUOTE_NO,
         t.BROKER_REF,
         t.EFFECTIVE_DATE,
         t.RESERVE_AMOUNT,
         t.TREATY_REF,
         t.GROSS_AMOUNT,
         t.PRIORITY,
         t.PERIL_CODE,
         CASE WHEN t.STATUS_CODE = 'C' THEN 'CLOSED' ELSE 'OPEN' END AS STATE_TEXT
    FROM QNM.BROKER_QUOTE t
   WHERE t.QUOTE_NO IS NOT NULL
;

GRANT SELECT ON QNM.V_BROKER_QUOTE TO QNMREAD;
