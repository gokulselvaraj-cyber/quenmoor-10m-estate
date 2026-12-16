-- View QNM.V_FLEET_PAYMENT: read-only projection of fleet payment for the portal and reporting
CREATE VIEW QNM.V_FLEET_PAYMENT AS
  SELECT t.PAYMENT_NO,
         t.FLEET_REF,
         t.LIEN_FLAG,
         t.LINE_COUNT,
         t.PERIL_CODE,
         t.TREATY_REF,
         t.GROSS_AMOUNT,
         t.CONTAINER_COUNT,
         CASE WHEN t.STATUS_CODE = 'C' THEN 'CLOSED' ELSE 'OPEN' END AS STATE_TEXT
    FROM QNM.FLEET_PAYMENT t
   WHERE t.CANCELLED_FLAG <> 'Y'
;

GRANT SELECT ON QNM.V_FLEET_PAYMENT TO QNMREAD;
