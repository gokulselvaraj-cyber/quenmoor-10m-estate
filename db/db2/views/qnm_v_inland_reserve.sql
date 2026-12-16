-- View QNM.V_INLAND_RESERVE: read-only projection of inland reserve for the portal and reporting
CREATE VIEW QNM.V_INLAND_RESERVE AS
  SELECT t.RESERVE_NO,
         t.INLAND_REF,
         t.UPDATED_TS,
         t.QUANTITY,
         t.CANCELLED_FLAG,
         t.PRIORITY,
         t.VESSEL_NAME,
         t.EXPIRY_DATE,
         CASE WHEN t.STATUS_CODE = 'C' THEN 'CLOSED' ELSE 'OPEN' END AS STATE_TEXT
    FROM QNM.INLAND_RESERVE t
   WHERE t.CANCELLED_FLAG <> 'Y'
;

GRANT SELECT ON QNM.V_INLAND_RESERVE TO QNMREAD;
