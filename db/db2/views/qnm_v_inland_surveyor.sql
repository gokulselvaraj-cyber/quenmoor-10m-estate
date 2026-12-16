-- View QNM.V_INLAND_SURVEYOR: read-only projection of inland surveyor for the portal and reporting
CREATE VIEW QNM.V_INLAND_SURVEYOR AS
  SELECT t.SURVEYOR_NO,
         t.INLAND_REF,
         t.LIEN_FLAG,
         t.QUANTITY,
         t.INSURED_NAME,
         t.BROKER_REF,
         t.REMARKS,
         t.TREATY_REF,
         CASE WHEN t.STATUS_CODE = 'C' THEN 'CLOSED' ELSE 'OPEN' END AS STATE_TEXT
    FROM QNM.INLAND_SURVEYOR t
   WHERE t.CANCELLED_FLAG <> 'Y'
;

GRANT SELECT ON QNM.V_INLAND_SURVEYOR TO QNMREAD;
