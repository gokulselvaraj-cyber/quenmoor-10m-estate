-- View QNM.V_EMEA_CARGO_BINDER: read-only projection of emea cargo binder for the portal and reporting
CREATE VIEW QNM.V_EMEA_CARGO_BINDER AS
  SELECT t.BINDER_NO,
         t.CARGO_REF,
         t.SETTLEMENT_DATE,
         t.CARGO_CLASS,
         t.QUANTITY,
         t.INSURED_NAME,
         t.PERIL_CODE,
         t.TREATY_REF,
         CASE WHEN t.STATUS_CODE = 'C' THEN 'CLOSED' ELSE 'OPEN' END AS STATE_TEXT
    FROM QNM.EMEA_CARGO_BINDER t
   WHERE t.CANCELLED_FLAG <> 'Y'
;

GRANT SELECT ON QNM.V_EMEA_CARGO_BINDER TO QNMREAD;
