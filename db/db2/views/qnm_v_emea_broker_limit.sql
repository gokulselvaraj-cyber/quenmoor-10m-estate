-- View QNM.V_EMEA_BROKER_LIMIT: read-only projection of emea broker limit for the portal and reporting
CREATE VIEW QNM.V_EMEA_BROKER_LIMIT AS
  SELECT t.LIMIT_NO,
         t.BROKER_REF,
         t.VESSEL_NAME,
         t.CONTAINER_COUNT,
         t.TREATY_REF,
         t.STATUS_CODE,
         t.GROSS_AMOUNT,
         t.QUANTITY,
         CASE WHEN t.STATUS_CODE = 'C' THEN 'CLOSED' ELSE 'OPEN' END AS STATE_TEXT
    FROM QNM.EMEA_BROKER_LIMIT t
   WHERE t.CANCELLED_FLAG <> 'Y'
;

GRANT SELECT ON QNM.V_EMEA_BROKER_LIMIT TO QNMREAD;
