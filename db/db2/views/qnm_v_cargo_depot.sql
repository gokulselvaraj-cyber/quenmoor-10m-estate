-- View QNM.V_CARGO_DEPOT: read-only projection of cargo depot for the portal and reporting
CREATE VIEW QNM.V_CARGO_DEPOT AS
  SELECT t.DEPOT_NO,
         t.CARGO_REF,
         t.PORT_OF_LOADING,
         t.RESERVE_AMOUNT,
         t.TREATY_REF,
         t.CONTACT_EMAIL,
         t.CONTAINER_COUNT,
         t.UPDATED_TS,
         CASE WHEN t.STATUS_CODE = 'C' THEN 'CLOSED' ELSE 'OPEN' END AS STATE_TEXT
    FROM QNM.CARGO_DEPOT t
   WHERE t.DEPOT_NO IS NOT NULL
;

GRANT SELECT ON QNM.V_CARGO_DEPOT TO QNMREAD;
