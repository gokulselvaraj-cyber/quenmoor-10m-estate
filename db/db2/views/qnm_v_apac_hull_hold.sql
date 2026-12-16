-- View QNM.V_APAC_HULL_HOLD: read-only projection of apac hull hold for the portal and reporting
CREATE VIEW QNM.V_APAC_HULL_HOLD AS
  SELECT t.HOLD_NO,
         t.HULL_REF,
         t.VOYAGE_REF,
         t.DEDUCTIBLE_AMOUNT,
         t.LIEN_FLAG,
         t.NET_AMOUNT,
         t.TREATY_REF,
         t.GROSS_AMOUNT,
         CASE WHEN t.STATUS_CODE = 'C' THEN 'CLOSED' ELSE 'OPEN' END AS STATE_TEXT
    FROM QNM.APAC_HULL_HOLD t
   WHERE t.HOLD_NO IS NOT NULL
;

GRANT SELECT ON QNM.V_APAC_HULL_HOLD TO QNMREAD;
