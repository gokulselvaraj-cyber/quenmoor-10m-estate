-- View QNM.V_CARGO_CLAIM: read-only projection of cargo claim for the portal and reporting
CREATE VIEW QNM.V_CARGO_CLAIM AS
  SELECT t.CLAIM_NO,
         t.CARGO_REF,
         t.QUANTITY,
         t.CONTAINER_COUNT,
         t.BROKER_REF,
         t.EFFECTIVE_DATE,
         t.PERIL_CODE,
         t.PRIORITY,
         CASE WHEN t.STATUS_CODE = 'C' THEN 'CLOSED' ELSE 'OPEN' END AS STATE_TEXT
    FROM QNM.CARGO_CLAIM t
   WHERE t.CLAIM_NO IS NOT NULL
;

GRANT SELECT ON QNM.V_CARGO_CLAIM TO QNMREAD;
