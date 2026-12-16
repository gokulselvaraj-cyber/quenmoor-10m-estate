      * ==================================================================
      * COPYBOOK : CLAC00UU - EMEA CARGO CLAUSE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CLAC00UU.
           05  CLAC-REC-TYPE        PIC X(2).
           05  CLAC-CLAUSE-NO             PIC X(12).
           05  CLAC-CARGO-REF             PIC X(10).
           05  CLAC-INSURED-NAME          PIC X(60).
           05  CLAC-REMARKS               PIC X(120).
           05  CLAC-CURRENCY-CODE         PIC X(3).
           05  CLAC-STATUS-CODE           PIC X(3).
           05  CLAC-PORT-OF-LOADING       PIC X(5).
           05  CLAC-SURVEYOR-REF          PIC X(12).
           05  CLAC-UPDATED-TS            PIC X(26).
           05  CLAC-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  CLAC-COUNTRY-CODE          PIC X(2).
           05  CLAC-BROKER-REF            PIC X(14).
           05  CLAC-PERIL-CODE            PIC X(4).
           05  CLAC-FILLER          PIC X(22).
