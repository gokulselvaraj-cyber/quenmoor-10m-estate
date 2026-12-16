-- View QNM.V_CARGO_ADJUSTER: read-only projection of cargo adjuster for the portal and reporting
CREATE VIEW QNM.V_CARGO_ADJUSTER AS
  SELECT t.ADJUSTER_NO,
         t.CARGO_REF,
         t.QUANTITY,
         t.CONTACT_EMAIL,
         t.CANCELLED_FLAG,
         t.LIEN_FLAG,
         t.TAX_AMOUNT,
         t.REMARKS,
         CASE WHEN t.STATUS_CODE = 'C' THEN 'CLOSED' ELSE 'OPEN' END AS STATE_TEXT
    FROM QNM.CARGO_ADJUSTER t
   WHERE t.CANCELLED_FLAG <> 'Y'
;

GRANT SELECT ON QNM.V_CARGO_ADJUSTER TO QNMREAD;
