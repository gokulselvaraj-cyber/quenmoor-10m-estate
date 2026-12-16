-- View QNM.V_FLEET_EXCESS: read-only projection of fleet excess for the portal and reporting
CREATE VIEW QNM.V_FLEET_EXCESS AS
  SELECT t.EXCESS_NO,
         t.FLEET_REF,
         t.BROKER_REF,
         t.APPROVED_FLAG,
         t.RATE_PCT,
         t.SUM_INSURED,
         t.CANCELLED_FLAG,
         t.LIEN_FLAG,
         CASE WHEN t.STATUS_CODE = 'C' THEN 'CLOSED' ELSE 'OPEN' END AS STATE_TEXT
    FROM QNM.FLEET_EXCESS t
   WHERE t.CANCELLED_FLAG <> 'Y'
;

GRANT SELECT ON QNM.V_FLEET_EXCESS TO QNMREAD;
