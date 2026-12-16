-- View QNM.V_MARINE_AUDIT: read-only projection of marine audit for the portal and reporting
CREATE VIEW QNM.V_MARINE_AUDIT AS
  SELECT t.AUDIT_NO,
         t.MARINE_REF,
         t.VESSEL_NAME,
         t.PORT_OF_LOADING,
         t.BROKER_REF,
         t.TAX_AMOUNT,
         t.PRIORITY,
         t.GROSS_WEIGHT_KG,
         CASE WHEN t.STATUS_CODE = 'C' THEN 'CLOSED' ELSE 'OPEN' END AS STATE_TEXT
    FROM QNM.MARINE_AUDIT t
   WHERE t.AUDIT_NO IS NOT NULL
;

GRANT SELECT ON QNM.V_MARINE_AUDIT TO QNMREAD;
