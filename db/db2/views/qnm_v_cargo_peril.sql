-- View QNM.V_CARGO_PERIL: read-only projection of cargo peril for the portal and reporting
CREATE VIEW QNM.V_CARGO_PERIL AS
  SELECT t.PERIL_NO,
         t.CARGO_REF,
         t.INSURED_NAME,
         t.PORT_OF_LOADING,
         t.STATUS_CODE,
         t.GROSS_WEIGHT_KG,
         t.LINE_COUNT,
         t.VOYAGE_REF,
         CASE WHEN t.STATUS_CODE = 'C' THEN 'CLOSED' ELSE 'OPEN' END AS STATE_TEXT
    FROM QNM.CARGO_PERIL t
   WHERE t.PERIL_NO IS NOT NULL
;

GRANT SELECT ON QNM.V_CARGO_PERIL TO QNMREAD;
