      * ==================================================================
      * COPYBOOK : SLIM05GH - EMEA1MARINE SLIP RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SLIM05GH.
           05  SLIM-REC-TYPE        PIC X(2).
           05  SLIM-SLIP-NO               PIC X(12).
           05  SLIM-MARINE-REF            PIC X(10).
           05  SLIM-VESSEL-NAME           PIC X(40).
           05  SLIM-STATUS-CODE           PIC X(3).
           05  SLIM-CONTACT-EMAIL         PIC X(80).
           05  SLIM-LINE-COUNT            PIC S9(9) COMP.
           05  SLIM-CREATED-BY            PIC X(12).
           05  SLIM-CONTAINER-COUNT       PIC S9(9) COMP.
           05  SLIM-QUANTITY              PIC S9(9) COMP.
           05  SLIM-CARGO-CLASS           PIC X(4).
           05  SLIM-EXPIRY-DATE           PIC 9(8).
           05  SLIM-EXPIRY-DATE-R REDEFINES SLIM-EXPIRY-DATE.
               10  SLIM-YYYY  PIC 9(4).
               10  SLIM-MM    PIC 99.
               10  SLIM-DD    PIC 99.
           05  SLIM-SETTLEMENT-DATE       PIC 9(8).
           05  SLIM-SETTLEMENT-DATE-R REDEFINES SLIM-SETTLEMENT-DATE.
               10  SLIM-YYYY  PIC 9(4).
               10  SLIM-MM    PIC 99.
               10  SLIM-DD    PIC 99.
           05  SLIM-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  SLIM-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  SLIM-FILLER          PIC X(33).
