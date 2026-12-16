-- View QNM.V_HULL_ADJUSTER: read-only projection of hull adjuster for the portal and reporting
CREATE VIEW QNM.V_HULL_ADJUSTER AS
  SELECT t.ADJUSTER_NO,
         t.HULL_REF,
         t.PERIL_CODE,
         t.TREATY_REF,
         t.CREATED_BY,
         t.BROKER_REF,
         t.PRIORITY,
         t.GROSS_AMOUNT,
         CASE WHEN t.STATUS_CODE = 'C' THEN 'CLOSED' ELSE 'OPEN' END AS STATE_TEXT
    FROM QNM.HULL_ADJUSTER t
   WHERE t.ADJUSTER_NO IS NOT NULL
;

GRANT SELECT ON QNM.V_HULL_ADJUSTER TO QNMREAD;
