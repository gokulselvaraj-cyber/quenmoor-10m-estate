      * ==================================================================
      * COPYBOOK : RENH07MH - IBERIA1HULL RENEWAL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RENH07MH.
           05  RENH-REC-TYPE        PIC X(2).
           05  RENH-RENEWAL-NO            PIC X(12).
           05  RENH-HULL-REF              PIC X(12).
           05  RENH-PERIL-CODE            PIC X(4).
           05  RENH-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  RENH-SURVEYOR-REF          PIC X(12).
           05  RENH-EXPIRY-DATE           PIC 9(8).
           05  RENH-EXPIRY-DATE-R REDEFINES RENH-EXPIRY-DATE.
               10  RENH-YYYY  PIC 9(4).
               10  RENH-MM    PIC 99.
               10  RENH-DD    PIC 99.
           05  RENH-SETTLEMENT-DATE       PIC 9(8).
           05  RENH-SETTLEMENT-DATE-R REDEFINES RENH-SETTLEMENT-DATE.
               10  RENH-YYYY  PIC 9(4).
               10  RENH-MM    PIC 99.
               10  RENH-DD    PIC 99.
           05  RENH-BROKER-REF            PIC X(14).
           05  RENH-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  RENH-INSURED-NAME          PIC X(60).
           05  RENH-CONTAINER-COUNT       PIC S9(9) COMP.
           05  RENH-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  RENH-APPROVED-FLAG         PIC X.
           05  RENH-VESSEL-NAME           PIC X(40).
           05  RENH-FILLER          PIC X(33).
