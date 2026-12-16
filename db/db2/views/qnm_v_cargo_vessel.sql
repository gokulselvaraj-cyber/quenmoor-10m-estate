-- View QNM.V_CARGO_VESSEL: read-only projection of cargo vessel for the portal and reporting
CREATE VIEW QNM.V_CARGO_VESSEL AS
  SELECT t.VESSEL_NO,
         t.CARGO_REF,
         t.PERIL_CODE,
         t.NET_AMOUNT,
         t.CREATED_TS,
         t.GROSS_WEIGHT_KG,
         t.VOYAGE_REF,
         t.PORT_OF_LOADING,
         CASE WHEN t.STATUS_CODE = 'C' THEN 'CLOSED' ELSE 'OPEN' END AS STATE_TEXT
    FROM QNM.CARGO_VESSEL t
   WHERE t.VESSEL_NO IS NOT NULL
;

GRANT SELECT ON QNM.V_CARGO_VESSEL TO QNMREAD;
