-- View QNM.V_FLEET_LIMIT: read-only projection of fleet limit for the portal and reporting
CREATE VIEW QNM.V_FLEET_LIMIT AS
  SELECT t.LIMIT_NO,
         t.FLEET_REF,
         t.CARGO_CLASS,
         t.INSURED_NAME,
         t.TREATY_REF,
         t.SETTLEMENT_DATE,
         t.COUNTRY_CODE,
         t.QUANTITY,
         CASE WHEN t.STATUS_CODE = 'C' THEN 'CLOSED' ELSE 'OPEN' END AS STATE_TEXT
    FROM QNM.FLEET_LIMIT t
   WHERE t.CANCELLED_FLAG <> 'Y'
;

GRANT SELECT ON QNM.V_FLEET_LIMIT TO QNMREAD;
