-- View QNM.V_CARGO_SLIP: read-only projection of cargo slip for the portal and reporting
CREATE VIEW QNM.V_CARGO_SLIP AS
  SELECT t.SLIP_NO,
         t.CARGO_REF,
         t.COUNTRY_CODE,
         t.CANCELLED_FLAG,
         t.INSURED_NAME,
         t.CONTACT_EMAIL,
         t.DEDUCTIBLE_AMOUNT,
         t.PERIL_CODE,
         CASE WHEN t.STATUS_CODE = 'C' THEN 'CLOSED' ELSE 'OPEN' END AS STATE_TEXT
    FROM QNM.CARGO_SLIP t
   WHERE t.CANCELLED_FLAG <> 'Y'
;

GRANT SELECT ON QNM.V_CARGO_SLIP TO QNMREAD;
