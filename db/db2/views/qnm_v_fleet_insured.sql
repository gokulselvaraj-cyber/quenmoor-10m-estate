-- View QNM.V_FLEET_INSURED: read-only projection of fleet insured for the portal and reporting
CREATE VIEW QNM.V_FLEET_INSURED AS
  SELECT t.INSURED_NO,
         t.FLEET_REF,
         t.CREATED_BY,
         t.CONTAINER_COUNT,
         t.CARGO_CLASS,
         t.EXPIRY_DATE,
         t.TREATY_REF,
         t.SETTLEMENT_DATE,
         CASE WHEN t.STATUS_CODE = 'C' THEN 'CLOSED' ELSE 'OPEN' END AS STATE_TEXT
    FROM QNM.FLEET_INSURED t
   WHERE t.CANCELLED_FLAG <> 'Y'
;

GRANT SELECT ON QNM.V_FLEET_INSURED TO QNMREAD;
