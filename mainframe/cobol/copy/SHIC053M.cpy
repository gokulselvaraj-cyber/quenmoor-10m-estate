      * ==================================================================
      * COPYBOOK : SHIC053M - EMEA1CARGO SHIPMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SHIC053M.
           05  SHIC-REC-TYPE        PIC X(2).
           05  SHIC-SHIPMENT-NO           PIC X(12).
           05  SHIC-CARGO-REF             PIC X(10).
           05  SHIC-APPROVED-FLAG         PIC X.
           05  SHIC-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  SHIC-CREATED-BY            PIC X(12).
           05  SHIC-REMARKS               PIC X(120).
           05  SHIC-PERIL-CODE            PIC X(4).
           05  SHIC-STATUS-CODE           PIC X(3).
           05  SHIC-PORT-OF-LOADING       PIC X(5).
           05  SHIC-FILLER          PIC X(26).
