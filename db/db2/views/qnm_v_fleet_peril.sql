-- View QNM.V_FLEET_PERIL: read-only projection of fleet peril for the portal and reporting
CREATE VIEW QNM.V_FLEET_PERIL AS
  SELECT t.PERIL_NO,
         t.FLEET_REF,
         t.INSURED_NAME,
         t.PERIL_CODE,
         t.TAX_AMOUNT,
         t.APPROVED_FLAG,
         t.SUM_INSURED,
         t.SETTLEMENT_DATE,
         CASE WHEN t.STATUS_CODE = 'C' THEN 'CLOSED' ELSE 'OPEN' END AS STATE_TEXT
    FROM QNM.FLEET_PERIL t
   WHERE t.PERIL_NO IS NOT NULL
;

GRANT SELECT ON QNM.V_FLEET_PERIL TO QNMREAD;
