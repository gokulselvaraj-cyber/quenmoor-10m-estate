-- View QNM.V_OFFSHORE_HOLD: read-only projection of offshore hold for the portal and reporting
CREATE VIEW QNM.V_OFFSHORE_HOLD AS
  SELECT t.HOLD_NO,
         t.OFFSHORE_REF,
         t.GROSS_AMOUNT,
         t.COUNTRY_CODE,
         t.LINE_COUNT,
         t.VESSEL_NAME,
         t.VOYAGE_REF,
         t.PORT_OF_LOADING,
         CASE WHEN t.STATUS_CODE = 'C' THEN 'CLOSED' ELSE 'OPEN' END AS STATE_TEXT
    FROM QNM.OFFSHORE_HOLD t
   WHERE t.HOLD_NO IS NOT NULL
;

GRANT SELECT ON QNM.V_OFFSHORE_HOLD TO QNMREAD;
