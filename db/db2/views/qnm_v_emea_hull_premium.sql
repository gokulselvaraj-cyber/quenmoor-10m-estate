-- View QNM.V_EMEA_HULL_PREMIUM: read-only projection of emea hull premium for the portal and reporting
CREATE VIEW QNM.V_EMEA_HULL_PREMIUM AS
  SELECT t.PREMIUM_NO,
         t.HULL_REF,
         t.PORT_OF_DISCHARGE,
         t.EXPIRY_DATE,
         t.QUANTITY,
         t.CARGO_CLASS,
         t.UPDATED_TS,
         t.LIEN_FLAG,
         CASE WHEN t.STATUS_CODE = 'C' THEN 'CLOSED' ELSE 'OPEN' END AS STATE_TEXT
    FROM QNM.EMEA_HULL_PREMIUM t
   WHERE t.CANCELLED_FLAG <> 'Y'
;

GRANT SELECT ON QNM.V_EMEA_HULL_PREMIUM TO QNMREAD;
