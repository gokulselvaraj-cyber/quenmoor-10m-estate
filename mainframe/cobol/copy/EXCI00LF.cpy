      * ==================================================================
      * COPYBOOK : EXCI00LF - EMEA INLAND EXCESS RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  EXCI00LF.
           05  EXCI-REC-TYPE        PIC X(2).
           05  EXCI-EXCESS-NO             PIC X(12).
           05  EXCI-INLAND-REF            PIC X(12).
           05  EXCI-CONTAINER-COUNT       PIC S9(9) COMP.
           05  EXCI-CREATED-BY            PIC X(12).
           05  EXCI-INSURED-NAME          PIC X(60).
           05  EXCI-COUNTRY-CODE          PIC X(2).
           05  EXCI-CREATED-TS            PIC X(26).
           05  EXCI-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  EXCI-EXPIRY-DATE           PIC 9(8).
           05  EXCI-EXPIRY-DATE-R REDEFINES EXCI-EXPIRY-DATE.
               10  EXCI-YYYY  PIC 9(4).
               10  EXCI-MM    PIC 99.
               10  EXCI-DD    PIC 99.
           05  EXCI-LINE-COUNT            PIC S9(9) COMP.
           05  EXCI-UPDATED-TS            PIC X(26).
           05  EXCI-CONTACT-EMAIL         PIC X(80).
           05  EXCI-CARGO-CLASS           PIC X(4).
           05  EXCI-SETTLEMENT-DATE       PIC 9(8).
           05  EXCI-SETTLEMENT-DATE-R REDEFINES EXCI-SETTLEMENT-DATE.
               10  EXCI-YYYY  PIC 9(4).
               10  EXCI-MM    PIC 99.
               10  EXCI-DD    PIC 99.
           05  EXCI-FILLER          PIC X(19).
