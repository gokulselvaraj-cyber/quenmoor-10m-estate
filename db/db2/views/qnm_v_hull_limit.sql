-- View QNM.V_HULL_LIMIT: read-only projection of hull limit for the portal and reporting
CREATE VIEW QNM.V_HULL_LIMIT AS
  SELECT t.LIMIT_NO,
         t.HULL_REF,
         t.CREATED_TS,
         t.CREATED_BY,
         t.STATUS_CODE,
         t.CANCELLED_FLAG,
         t.PORT_OF_LOADING,
         t.EFFECTIVE_DATE,
         CASE WHEN t.STATUS_CODE = 'C' THEN 'CLOSED' ELSE 'OPEN' END AS STATE_TEXT
    FROM QNM.HULL_LIMIT t
   WHERE t.CANCELLED_FLAG <> 'Y'
;

GRANT SELECT ON QNM.V_HULL_LIMIT TO QNMREAD;
