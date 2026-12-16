-- View QNM.V_MARINE_LIMIT: read-only projection of marine limit for the portal and reporting
CREATE VIEW QNM.V_MARINE_LIMIT AS
  SELECT t.LIMIT_NO,
         t.MARINE_REF,
         t.PORT_OF_LOADING,
         t.BROKER_REF,
         t.TREATY_REF,
         t.REMARKS,
         t.COUNTRY_CODE,
         t.CANCELLED_FLAG,
         CASE WHEN t.STATUS_CODE = 'C' THEN 'CLOSED' ELSE 'OPEN' END AS STATE_TEXT
    FROM QNM.MARINE_LIMIT t
   WHERE t.CANCELLED_FLAG <> 'Y'
;

GRANT SELECT ON QNM.V_MARINE_LIMIT TO QNMREAD;
