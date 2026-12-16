-- View QNM.V_FLEET_CLAUSE: read-only projection of fleet clause for the portal and reporting
CREATE VIEW QNM.V_FLEET_CLAUSE AS
  SELECT t.CLAUSE_NO,
         t.FLEET_REF,
         t.CURRENCY_CODE,
         t.INSURED_NAME,
         t.QUANTITY,
         t.VESSEL_NAME,
         t.CANCELLED_FLAG,
         t.LINE_COUNT,
         CASE WHEN t.STATUS_CODE = 'C' THEN 'CLOSED' ELSE 'OPEN' END AS STATE_TEXT
    FROM QNM.FLEET_CLAUSE t
   WHERE t.CANCELLED_FLAG <> 'Y'
;

GRANT SELECT ON QNM.V_FLEET_CLAUSE TO QNMREAD;
