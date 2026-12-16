-- View QNM.V_TRANSIT_SLIP: read-only projection of transit slip for the portal and reporting
CREATE VIEW QNM.V_TRANSIT_SLIP AS
  SELECT t.SLIP_NO,
         t.TRANSIT_REF,
         t.EFFECTIVE_DATE,
         t.SETTLEMENT_DATE,
         t.EXPIRY_DATE,
         t.SUM_INSURED,
         t.REMARKS,
         t.SURVEYOR_REF,
         CASE WHEN t.STATUS_CODE = 'C' THEN 'CLOSED' ELSE 'OPEN' END AS STATE_TEXT
    FROM QNM.TRANSIT_SLIP t
   WHERE t.SLIP_NO IS NOT NULL
;

GRANT SELECT ON QNM.V_TRANSIT_SLIP TO QNMREAD;
