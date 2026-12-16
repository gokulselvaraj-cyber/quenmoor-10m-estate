-- View QNM.V_STORAGE_HOLD: read-only projection of storage hold for the portal and reporting
CREATE VIEW QNM.V_STORAGE_HOLD AS
  SELECT t.HOLD_NO,
         t.STORAGE_REF,
         t.NET_AMOUNT,
         t.CONTACT_EMAIL,
         t.TREATY_REF,
         t.APPROVED_FLAG,
         t.DEDUCTIBLE_AMOUNT,
         t.INSURED_NAME,
         CASE WHEN t.STATUS_CODE = 'C' THEN 'CLOSED' ELSE 'OPEN' END AS STATE_TEXT
    FROM QNM.STORAGE_HOLD t
   WHERE t.CANCELLED_FLAG <> 'Y'
;

GRANT SELECT ON QNM.V_STORAGE_HOLD TO QNMREAD;
