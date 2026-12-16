-- View QNM.V_MARINE_RESERVE: read-only projection of marine reserve for the portal and reporting
CREATE VIEW QNM.V_MARINE_RESERVE AS
  SELECT t.RESERVE_NO,
         t.MARINE_REF,
         t.VESSEL_NAME,
         t.STATUS_CODE,
         t.RESERVE_AMOUNT,
         t.TREATY_REF,
         t.CANCELLED_FLAG,
         t.RATE_PCT,
         CASE WHEN t.STATUS_CODE = 'C' THEN 'CLOSED' ELSE 'OPEN' END AS STATE_TEXT
    FROM QNM.MARINE_RESERVE t
   WHERE t.CANCELLED_FLAG <> 'Y'
;

GRANT SELECT ON QNM.V_MARINE_RESERVE TO QNMREAD;
