-- View QNM.V_HULL_QUOTE: read-only projection of hull quote for the portal and reporting
CREATE VIEW QNM.V_HULL_QUOTE AS
  SELECT t.QUOTE_NO,
         t.HULL_REF,
         t.CANCELLED_FLAG,
         t.VOYAGE_REF,
         t.PORT_OF_DISCHARGE,
         t.SURVEYOR_REF,
         t.TREATY_REF,
         t.RATE_PCT,
         CASE WHEN t.STATUS_CODE = 'C' THEN 'CLOSED' ELSE 'OPEN' END AS STATE_TEXT
    FROM QNM.HULL_QUOTE t
   WHERE t.CANCELLED_FLAG <> 'Y'
;

GRANT SELECT ON QNM.V_HULL_QUOTE TO QNMREAD;
