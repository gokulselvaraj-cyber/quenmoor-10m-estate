-- View QNM.V_EMEA_HULL_LIMIT: read-only projection of emea hull limit for the portal and reporting
CREATE VIEW QNM.V_EMEA_HULL_LIMIT AS
  SELECT t.LIMIT_NO,
         t.HULL_REF,
         t.CANCELLED_FLAG,
         t.RESERVE_AMOUNT,
         t.CONTACT_EMAIL,
         t.INSURED_NAME,
         t.VOYAGE_REF,
         t.SURVEYOR_REF,
         CASE WHEN t.STATUS_CODE = 'C' THEN 'CLOSED' ELSE 'OPEN' END AS STATE_TEXT
    FROM QNM.EMEA_HULL_LIMIT t
   WHERE t.CANCELLED_FLAG <> 'Y'
;

GRANT SELECT ON QNM.V_EMEA_HULL_LIMIT TO QNMREAD;
