-- View QNM.V_APAC_FLEET_VESSEL: read-only projection of apac fleet vessel for the portal and reporting
CREATE VIEW QNM.V_APAC_FLEET_VESSEL AS
  SELECT t.VESSEL_NO,
         t.FLEET_REF,
         t.CANCELLED_FLAG,
         t.SUM_INSURED,
         t.UPDATED_TS,
         t.NET_AMOUNT,
         t.BROKER_REF,
         t.TREATY_REF,
         CASE WHEN t.STATUS_CODE = 'C' THEN 'CLOSED' ELSE 'OPEN' END AS STATE_TEXT
    FROM QNM.APAC_FLEET_VESSEL t
   WHERE t.CANCELLED_FLAG <> 'Y'
;

GRANT SELECT ON QNM.V_APAC_FLEET_VESSEL TO QNMREAD;
