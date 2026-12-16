      * ==================================================================
      * COPYBOOK : ENDO01E5 - APAC OFFSHORE ENDORSEMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ENDO01E5.
           05  ENDO-REC-TYPE        PIC X(2).
           05  ENDO-ENDORSEMENT-NO        PIC X(12).
           05  ENDO-OFFSHORE-REF          PIC X(10).
           05  ENDO-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  ENDO-PORT-OF-LOADING       PIC X(5).
           05  ENDO-COUNTRY-CODE          PIC X(2).
           05  ENDO-CREATED-TS            PIC X(26).
           05  ENDO-QUANTITY              PIC S9(9) COMP.
           05  ENDO-INSURED-NAME          PIC X(60).
           05  ENDO-REMARKS               PIC X(120).
           05  ENDO-CREATED-BY            PIC X(12).
           05  ENDO-LINE-COUNT            PIC S9(9) COMP.
           05  ENDO-FILLER          PIC X(21).
