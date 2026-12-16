-- View QNM.V_APAC_CARGO_TREATY: read-only projection of apac cargo treaty for the portal and reporting
CREATE VIEW QNM.V_APAC_CARGO_TREATY AS
  SELECT t.TREATY_NO,
         t.CARGO_REF,
         t.PRIORITY,
         t.GROSS_AMOUNT,
         t.STATUS_CODE,
         t.REMARKS,
         t.SETTLEMENT_DATE,
         t.VOYAGE_REF,
         CASE WHEN t.STATUS_CODE = 'C' THEN 'CLOSED' ELSE 'OPEN' END AS STATE_TEXT
    FROM QNM.APAC_CARGO_TREATY t
   WHERE t.CANCELLED_FLAG <> 'Y'
;

GRANT SELECT ON QNM.V_APAC_CARGO_TREATY TO QNMREAD;
