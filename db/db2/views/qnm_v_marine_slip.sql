-- View QNM.V_MARINE_SLIP: read-only projection of marine slip for the portal and reporting
CREATE VIEW QNM.V_MARINE_SLIP AS
  SELECT t.SLIP_NO,
         t.MARINE_REF,
         t.RATE_PCT,
         t.VOYAGE_REF,
         t.TAX_AMOUNT,
         t.INSURED_NAME,
         t.LINE_COUNT,
         t.CANCELLED_FLAG,
         CASE WHEN t.STATUS_CODE = 'C' THEN 'CLOSED' ELSE 'OPEN' END AS STATE_TEXT
    FROM QNM.MARINE_SLIP t
   WHERE t.CANCELLED_FLAG <> 'Y'
;

GRANT SELECT ON QNM.V_MARINE_SLIP TO QNMREAD;
