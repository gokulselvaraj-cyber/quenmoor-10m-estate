-- View QNM.V_HULL_INCIDENT: read-only projection of hull incident for the portal and reporting
CREATE VIEW QNM.V_HULL_INCIDENT AS
  SELECT t.INCIDENT_NO,
         t.HULL_REF,
         t.CARGO_CLASS,
         t.CREATED_BY,
         t.TREATY_REF,
         t.PRIORITY,
         t.CANCELLED_FLAG,
         t.CREATED_TS,
         CASE WHEN t.STATUS_CODE = 'C' THEN 'CLOSED' ELSE 'OPEN' END AS STATE_TEXT
    FROM QNM.HULL_INCIDENT t
   WHERE t.CANCELLED_FLAG <> 'Y'
;

GRANT SELECT ON QNM.V_HULL_INCIDENT TO QNMREAD;
