-- View QNM.V_FLEET_VOYAGE: read-only projection of fleet voyage for the portal and reporting
CREATE VIEW QNM.V_FLEET_VOYAGE AS
  SELECT t.VOYAGE_NO,
         t.FLEET_REF,
         t.PERIL_CODE,
         t.GROSS_AMOUNT,
         t.TREATY_REF,
         t.UPDATED_TS,
         t.APPROVED_FLAG,
         t.RESERVE_AMOUNT,
         CASE WHEN t.STATUS_CODE = 'C' THEN 'CLOSED' ELSE 'OPEN' END AS STATE_TEXT
    FROM QNM.FLEET_VOYAGE t
   WHERE t.VOYAGE_NO IS NOT NULL
;

GRANT SELECT ON QNM.V_FLEET_VOYAGE TO QNMREAD;
