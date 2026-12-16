-- View QNM.V_BROKER_HOLD: read-only projection of broker hold for the portal and reporting
CREATE VIEW QNM.V_BROKER_HOLD AS
  SELECT t.HOLD_NO,
         t.BROKER_REF,
         t.TAX_AMOUNT,
         t.VOYAGE_REF,
         t.GROSS_AMOUNT,
         t.COUNTRY_CODE,
         t.PORT_OF_LOADING,
         t.VESSEL_NAME,
         CASE WHEN t.STATUS_CODE = 'C' THEN 'CLOSED' ELSE 'OPEN' END AS STATE_TEXT
    FROM QNM.BROKER_HOLD t
   WHERE t.HOLD_NO IS NOT NULL
;

GRANT SELECT ON QNM.V_BROKER_HOLD TO QNMREAD;
