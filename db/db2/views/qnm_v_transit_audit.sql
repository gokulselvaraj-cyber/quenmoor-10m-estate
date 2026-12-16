-- View QNM.V_TRANSIT_AUDIT: read-only projection of transit audit for the portal and reporting
CREATE VIEW QNM.V_TRANSIT_AUDIT AS
  SELECT t.AUDIT_NO,
         t.TRANSIT_REF,
         t.CANCELLED_FLAG,
         t.BROKER_REF,
         t.SUM_INSURED,
         t.SURVEYOR_REF,
         t.RATE_PCT,
         t.VESSEL_NAME,
         CASE WHEN t.STATUS_CODE = 'C' THEN 'CLOSED' ELSE 'OPEN' END AS STATE_TEXT
    FROM QNM.TRANSIT_AUDIT t
   WHERE t.CANCELLED_FLAG <> 'Y'
;

GRANT SELECT ON QNM.V_TRANSIT_AUDIT TO QNMREAD;
