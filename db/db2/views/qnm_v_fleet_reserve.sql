-- View QNM.V_FLEET_RESERVE: read-only projection of fleet reserve for the portal and reporting
CREATE VIEW QNM.V_FLEET_RESERVE AS
  SELECT t.RESERVE_NO,
         t.FLEET_REF,
         t.CREATED_BY,
         t.CANCELLED_FLAG,
         t.VESSEL_NAME,
         t.REMARKS,
         t.GROSS_WEIGHT_KG,
         t.NET_AMOUNT,
         CASE WHEN t.STATUS_CODE = 'C' THEN 'CLOSED' ELSE 'OPEN' END AS STATE_TEXT
    FROM QNM.FLEET_RESERVE t
   WHERE t.CANCELLED_FLAG <> 'Y'
;

GRANT SELECT ON QNM.V_FLEET_RESERVE TO QNMREAD;
