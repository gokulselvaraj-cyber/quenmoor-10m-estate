-- View QNM.V_TRANSIT_BINDER: read-only projection of transit binder for the portal and reporting
CREATE VIEW QNM.V_TRANSIT_BINDER AS
  SELECT t.BINDER_NO,
         t.TRANSIT_REF,
         t.PRIORITY,
         t.GROSS_WEIGHT_KG,
         t.LINE_COUNT,
         t.TAX_AMOUNT,
         t.GROSS_AMOUNT,
         t.TREATY_REF,
         CASE WHEN t.STATUS_CODE = 'C' THEN 'CLOSED' ELSE 'OPEN' END AS STATE_TEXT
    FROM QNM.TRANSIT_BINDER t
   WHERE t.CANCELLED_FLAG <> 'Y'
;

GRANT SELECT ON QNM.V_TRANSIT_BINDER TO QNMREAD;
