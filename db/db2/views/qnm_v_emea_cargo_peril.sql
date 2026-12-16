-- View QNM.V_EMEA_CARGO_PERIL: read-only projection of emea cargo peril for the portal and reporting
CREATE VIEW QNM.V_EMEA_CARGO_PERIL AS
  SELECT t.PERIL_NO,
         t.CARGO_REF,
         t.STATUS_CODE,
         t.INSURED_NAME,
         t.SETTLEMENT_DATE,
         t.SUM_INSURED,
         t.CREATED_TS,
         t.LIEN_FLAG,
         CASE WHEN t.STATUS_CODE = 'C' THEN 'CLOSED' ELSE 'OPEN' END AS STATE_TEXT
    FROM QNM.EMEA_CARGO_PERIL t
   WHERE t.PERIL_NO IS NOT NULL
;

GRANT SELECT ON QNM.V_EMEA_CARGO_PERIL TO QNMREAD;
