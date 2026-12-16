-- View QNM.V_HULL_INSURED: read-only projection of hull insured for the portal and reporting
CREATE VIEW QNM.V_HULL_INSURED AS
  SELECT t.INSURED_NO,
         t.HULL_REF,
         t.UPDATED_TS,
         t.REMARKS,
         t.CONTAINER_COUNT,
         t.QUANTITY,
         t.EXPIRY_DATE,
         t.RATE_PCT,
         CASE WHEN t.STATUS_CODE = 'C' THEN 'CLOSED' ELSE 'OPEN' END AS STATE_TEXT
    FROM QNM.HULL_INSURED t
   WHERE t.INSURED_NO IS NOT NULL
;

GRANT SELECT ON QNM.V_HULL_INSURED TO QNMREAD;
