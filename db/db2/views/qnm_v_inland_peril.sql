-- View QNM.V_INLAND_PERIL: read-only projection of inland peril for the portal and reporting
CREATE VIEW QNM.V_INLAND_PERIL AS
  SELECT t.PERIL_NO,
         t.INLAND_REF,
         t.EXPIRY_DATE,
         t.CONTAINER_COUNT,
         t.VESSEL_NAME,
         t.CARGO_CLASS,
         t.QUANTITY,
         t.SURVEYOR_REF,
         CASE WHEN t.STATUS_CODE = 'C' THEN 'CLOSED' ELSE 'OPEN' END AS STATE_TEXT
    FROM QNM.INLAND_PERIL t
   WHERE t.PERIL_NO IS NOT NULL
;

GRANT SELECT ON QNM.V_INLAND_PERIL TO QNMREAD;
