      * ==================================================================
      * COPYBOOK : ENDO03M5 - GULF OFFSHORE ENDORSEMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ENDO03M5.
           05  ENDO-REC-TYPE        PIC X(2).
           05  ENDO-ENDORSEMENT-NO        PIC X(12).
           05  ENDO-OFFSHORE-REF          PIC X(16).
           05  ENDO-REMARKS               PIC X(120).
           05  ENDO-STATUS-CODE           PIC X(3).
           05  ENDO-EXPIRY-DATE           PIC 9(8).
           05  ENDO-EXPIRY-DATE-R REDEFINES ENDO-EXPIRY-DATE.
               10  ENDO-YYYY  PIC 9(4).
               10  ENDO-MM    PIC 99.
               10  ENDO-DD    PIC 99.
           05  ENDO-BROKER-REF            PIC X(14).
           05  ENDO-PORT-OF-LOADING       PIC X(5).
           05  ENDO-COUNTRY-CODE          PIC X(2).
           05  ENDO-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  ENDO-CONTACT-EMAIL         PIC X(80).
           05  ENDO-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  ENDO-CARGO-CLASS           PIC X(4).
           05  ENDO-PRIORITY              PIC S9(9) COMP.
           05  ENDO-CREATED-BY            PIC X(12).
           05  ENDO-FILLER          PIC X(21).
