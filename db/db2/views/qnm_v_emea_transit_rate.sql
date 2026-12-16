-- View QNM.V_EMEA_TRANSIT_RATE: read-only projection of emea transit rate for the portal and reporting
CREATE VIEW QNM.V_EMEA_TRANSIT_RATE AS
  SELECT t.RATE_NO,
         t.TRANSIT_REF,
         t.CANCELLED_FLAG,
         t.GROSS_WEIGHT_KG,
         t.RATE_PCT,
         t.CREATED_TS,
         t.VOYAGE_REF,
         t.PERIL_CODE,
         CASE WHEN t.STATUS_CODE = 'C' THEN 'CLOSED' ELSE 'OPEN' END AS STATE_TEXT
    FROM QNM.EMEA_TRANSIT_RATE t
   WHERE t.CANCELLED_FLAG <> 'Y'
;

GRANT SELECT ON QNM.V_EMEA_TRANSIT_RATE TO QNMREAD;
