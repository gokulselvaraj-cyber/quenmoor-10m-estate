-- View QNM.V_HULL_VESSEL: read-only projection of hull vessel for the portal and reporting
CREATE VIEW QNM.V_HULL_VESSEL AS
  SELECT t.VESSEL_NO,
         t.HULL_REF,
         t.RATE_PCT,
         t.GROSS_WEIGHT_KG,
         t.CREATED_BY,
         t.CANCELLED_FLAG,
         t.CONTAINER_COUNT,
         t.LIEN_FLAG,
         CASE WHEN t.STATUS_CODE = 'C' THEN 'CLOSED' ELSE 'OPEN' END AS STATE_TEXT
    FROM QNM.HULL_VESSEL t
   WHERE t.CANCELLED_FLAG <> 'Y'
;

GRANT SELECT ON QNM.V_HULL_VESSEL TO QNMREAD;
