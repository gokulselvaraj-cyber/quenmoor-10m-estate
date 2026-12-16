-- View QNM.V_FLEET_AUDIT: read-only projection of fleet audit for the portal and reporting
CREATE VIEW QNM.V_FLEET_AUDIT AS
  SELECT t.AUDIT_NO,
         t.FLEET_REF,
         t.EXPIRY_DATE,
         t.APPROVED_FLAG,
         t.BROKER_REF,
         t.TREATY_REF,
         t.CARGO_CLASS,
         t.LIEN_FLAG,
         CASE WHEN t.STATUS_CODE = 'C' THEN 'CLOSED' ELSE 'OPEN' END AS STATE_TEXT
    FROM QNM.FLEET_AUDIT t
   WHERE t.AUDIT_NO IS NOT NULL
;

GRANT SELECT ON QNM.V_FLEET_AUDIT TO QNMREAD;
