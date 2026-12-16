      * ==================================================================
      * COPYBOOK : ENDR05P5 - APAC1REINSURANCE ENDORSEMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ENDR05P5.
           05  ENDR-REC-TYPE        PIC X(2).
           05  ENDR-ENDORSEMENT-NO        PIC X(12).
           05  ENDR-REINSURANCE-REF       PIC X(16).
           05  ENDR-PORT-OF-LOADING       PIC X(5).
           05  ENDR-SURVEYOR-REF          PIC X(12).
           05  ENDR-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  ENDR-COUNTRY-CODE          PIC X(2).
           05  ENDR-CURRENCY-CODE         PIC X(3).
           05  ENDR-BROKER-REF            PIC X(14).
           05  ENDR-CONTAINER-COUNT       PIC S9(9) COMP.
           05  ENDR-LINE-COUNT            PIC S9(9) COMP.
           05  ENDR-CREATED-TS            PIC X(26).
           05  ENDR-EXPIRY-DATE           PIC 9(8).
           05  ENDR-EXPIRY-DATE-R REDEFINES ENDR-EXPIRY-DATE.
               10  ENDR-YYYY  PIC 9(4).
               10  ENDR-MM    PIC 99.
               10  ENDR-DD    PIC 99.
           05  ENDR-CREATED-BY            PIC X(12).
           05  ENDR-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  ENDR-FILLER          PIC X(33).
