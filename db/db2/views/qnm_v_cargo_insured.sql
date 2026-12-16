-- View QNM.V_CARGO_INSURED: read-only projection of cargo insured for the portal and reporting
CREATE VIEW QNM.V_CARGO_INSURED AS
  SELECT t.INSURED_NO,
         t.CARGO_REF,
         t.UPDATED_TS,
         t.COUNTRY_CODE,
         t.VESSEL_NAME,
         t.BROKER_REF,
         t.LIEN_FLAG,
         t.CURRENCY_CODE,
         CASE WHEN t.STATUS_CODE = 'C' THEN 'CLOSED' ELSE 'OPEN' END AS STATE_TEXT
    FROM QNM.CARGO_INSURED t
   WHERE t.INSURED_NO IS NOT NULL
;

GRANT SELECT ON QNM.V_CARGO_INSURED TO QNMREAD;
