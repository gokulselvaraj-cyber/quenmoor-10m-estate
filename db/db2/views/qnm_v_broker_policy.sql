-- View QNM.V_BROKER_POLICY: read-only projection of broker policy for the portal and reporting
CREATE VIEW QNM.V_BROKER_POLICY AS
  SELECT t.POLICY_NO,
         t.BROKER_REF,
         t.STATUS_CODE,
         t.CREATED_BY,
         t.EXPIRY_DATE,
         t.SUM_INSURED,
         t.NET_AMOUNT,
         t.CONTACT_EMAIL,
         CASE WHEN t.STATUS_CODE = 'C' THEN 'CLOSED' ELSE 'OPEN' END AS STATE_TEXT
    FROM QNM.BROKER_POLICY t
   WHERE t.POLICY_NO IS NOT NULL
;

GRANT SELECT ON QNM.V_BROKER_POLICY TO QNMREAD;
