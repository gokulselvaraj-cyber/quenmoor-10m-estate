-- View QNM.V_TRANSIT_PERIL: read-only projection of transit peril for the portal and reporting
CREATE VIEW QNM.V_TRANSIT_PERIL AS
  SELECT t.PERIL_NO,
         t.TRANSIT_REF,
         t.CREATED_BY,
         t.PORT_OF_LOADING,
         t.PERIL_CODE,
         t.APPROVED_FLAG,
         t.CREATED_TS,
         t.VOYAGE_REF,
         CASE WHEN t.STATUS_CODE = 'C' THEN 'CLOSED' ELSE 'OPEN' END AS STATE_TEXT
    FROM QNM.TRANSIT_PERIL t
   WHERE t.PERIL_NO IS NOT NULL
;

GRANT SELECT ON QNM.V_TRANSIT_PERIL TO QNMREAD;
