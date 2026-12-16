-- View QNM.V_FLEET_TARIFF: read-only projection of fleet tariff for the portal and reporting
CREATE VIEW QNM.V_FLEET_TARIFF AS
  SELECT t.TARIFF_NO,
         t.FLEET_REF,
         t.SUM_INSURED,
         t.TREATY_REF,
         t.CONTAINER_COUNT,
         t.VOYAGE_REF,
         t.CONTACT_EMAIL,
         t.PRIORITY,
         CASE WHEN t.STATUS_CODE = 'C' THEN 'CLOSED' ELSE 'OPEN' END AS STATE_TEXT
    FROM QNM.FLEET_TARIFF t
   WHERE t.CANCELLED_FLAG <> 'Y'
;

GRANT SELECT ON QNM.V_FLEET_TARIFF TO QNMREAD;
