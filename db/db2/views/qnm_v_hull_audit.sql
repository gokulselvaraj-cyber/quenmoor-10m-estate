-- View QNM.V_HULL_AUDIT: read-only projection of hull audit for the portal and reporting
CREATE VIEW QNM.V_HULL_AUDIT AS
  SELECT t.AUDIT_NO,
         t.HULL_REF,
         t.CARGO_CLASS,
         t.LINE_COUNT,
         t.CREATED_TS,
         t.VOYAGE_REF,
         t.SETTLEMENT_DATE,
         t.TAX_AMOUNT,
         CASE WHEN t.STATUS_CODE = 'C' THEN 'CLOSED' ELSE 'OPEN' END AS STATE_TEXT
    FROM QNM.HULL_AUDIT t
   WHERE t.AUDIT_NO IS NOT NULL
;

GRANT SELECT ON QNM.V_HULL_AUDIT TO QNMREAD;
