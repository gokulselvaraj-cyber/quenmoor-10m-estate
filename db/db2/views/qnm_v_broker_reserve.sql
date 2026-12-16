-- View QNM.V_BROKER_RESERVE: read-only projection of broker reserve for the portal and reporting
CREATE VIEW QNM.V_BROKER_RESERVE AS
  SELECT t.RESERVE_NO,
         t.BROKER_REF,
         t.GROSS_WEIGHT_KG,
         t.VOYAGE_REF,
         t.PERIL_CODE,
         t.TAX_AMOUNT,
         t.RATE_PCT,
         t.TREATY_REF,
         CASE WHEN t.STATUS_CODE = 'C' THEN 'CLOSED' ELSE 'OPEN' END AS STATE_TEXT
    FROM QNM.BROKER_RESERVE t
   WHERE t.CANCELLED_FLAG <> 'Y'
;

GRANT SELECT ON QNM.V_BROKER_RESERVE TO QNMREAD;
