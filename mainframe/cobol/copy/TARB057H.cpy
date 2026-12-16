      * ==================================================================
      * COPYBOOK : TARB057H - EMEA1BROKER TARIFF RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  TARB057H.
           05  TARB-REC-TYPE        PIC X(2).
           05  TARB-TARIFF-NO             PIC X(12).
           05  TARB-BROKER-REF            PIC X(16).
           05  TARB-INSURED-NAME          PIC X(60).
           05  TARB-APPROVED-FLAG         PIC X.
           05  TARB-COUNTRY-CODE          PIC X(2).
           05  TARB-TREATY-REF            PIC X(12).
           05  TARB-CREATED-TS            PIC X(26).
           05  TARB-CARGO-CLASS           PIC X(4).
           05  TARB-PORT-OF-LOADING       PIC X(5).
           05  TARB-EXPIRY-DATE           PIC 9(8).
           05  TARB-EXPIRY-DATE-R REDEFINES TARB-EXPIRY-DATE.
               10  TARB-YYYY  PIC 9(4).
               10  TARB-MM    PIC 99.
               10  TARB-DD    PIC 99.
           05  TARB-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  TARB-CONTAINER-COUNT       PIC S9(9) COMP.
           05  TARB-FILLER          PIC X(21).
