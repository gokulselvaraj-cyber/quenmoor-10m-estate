-- View QNM.V_EMEA_CARGO_HOLD: read-only projection of emea cargo hold for the portal and reporting
CREATE VIEW QNM.V_EMEA_CARGO_HOLD AS
  SELECT t.HOLD_NO,
         t.CARGO_REF,
         t.TREATY_REF,
         t.CONTACT_EMAIL,
         t.UPDATED_TS,
         t.CARGO_CLASS,
         t.LIEN_FLAG,
         t.CURRENCY_CODE,
         CASE WHEN t.STATUS_CODE = 'C' THEN 'CLOSED' ELSE 'OPEN' END AS STATE_TEXT
    FROM QNM.EMEA_CARGO_HOLD t
   WHERE t.CANCELLED_FLAG <> 'Y'
;

GRANT SELECT ON QNM.V_EMEA_CARGO_HOLD TO QNMREAD;
