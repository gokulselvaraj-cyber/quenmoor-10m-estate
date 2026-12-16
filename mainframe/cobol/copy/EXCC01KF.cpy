      * ==================================================================
      * COPYBOOK : EXCC01KF - APAC CARGO EXCESS RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  EXCC01KF.
           05  EXCC-REC-TYPE        PIC X(2).
           05  EXCC-EXCESS-NO             PIC X(12).
           05  EXCC-CARGO-REF             PIC X(10).
           05  EXCC-VOYAGE-REF            PIC X(16).
           05  EXCC-CREATED-BY            PIC X(12).
           05  EXCC-PRIORITY              PIC S9(9) COMP.
           05  EXCC-PORT-OF-DISCHARGE     PIC X(5).
           05  EXCC-INSURED-NAME          PIC X(60).
           05  EXCC-APPROVED-FLAG         PIC X.
           05  EXCC-CONTACT-EMAIL         PIC X(80).
           05  EXCC-COUNTRY-CODE          PIC X(2).
           05  EXCC-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  EXCC-SETTLEMENT-DATE       PIC 9(8).
           05  EXCC-SETTLEMENT-DATE-R REDEFINES EXCC-SETTLEMENT-DATE.
               10  EXCC-YYYY  PIC 9(4).
               10  EXCC-MM    PIC 99.
               10  EXCC-DD    PIC 99.
           05  EXCC-UPDATED-TS            PIC X(26).
           05  EXCC-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  EXCC-FILLER          PIC X(31).
