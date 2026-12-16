-- View QNM.V_FLEET_TREATY: read-only projection of fleet treaty for the portal and reporting
CREATE VIEW QNM.V_FLEET_TREATY AS
  SELECT t.TREATY_NO,
         t.FLEET_REF,
         t.PRIORITY,
         t.UPDATED_TS,
         t.STATUS_CODE,
         t.TAX_AMOUNT,
         t.CARGO_CLASS,
         t.LIEN_FLAG,
         CASE WHEN t.STATUS_CODE = 'C' THEN 'CLOSED' ELSE 'OPEN' END AS STATE_TEXT
    FROM QNM.FLEET_TREATY t
   WHERE t.TREATY_NO IS NOT NULL
;

GRANT SELECT ON QNM.V_FLEET_TREATY TO QNMREAD;
