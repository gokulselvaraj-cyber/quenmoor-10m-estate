-- View QNM.V_HULL_CONDITION: read-only projection of hull condition for the portal and reporting
CREATE VIEW QNM.V_HULL_CONDITION AS
  SELECT t.CONDITION_NO,
         t.HULL_REF,
         t.LINE_COUNT,
         t.STATUS_CODE,
         t.GROSS_AMOUNT,
         t.TREATY_REF,
         t.LIEN_FLAG,
         t.QUANTITY,
         CASE WHEN t.STATUS_CODE = 'C' THEN 'CLOSED' ELSE 'OPEN' END AS STATE_TEXT
    FROM QNM.HULL_CONDITION t
   WHERE t.CANCELLED_FLAG <> 'Y'
;

GRANT SELECT ON QNM.V_HULL_CONDITION TO QNMREAD;
