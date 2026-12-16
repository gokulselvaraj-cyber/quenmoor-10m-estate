      * ==================================================================
      * COPYBOOK : TARC06GH - AMER1CARGO TARIFF RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  TARC06GH.
           05  TARC-REC-TYPE        PIC X(2).
           05  TARC-TARIFF-NO             PIC X(12).
           05  TARC-CARGO-REF             PIC X(16).
           05  TARC-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  TARC-SETTLEMENT-DATE       PIC 9(8).
           05  TARC-SETTLEMENT-DATE-R REDEFINES TARC-SETTLEMENT-DATE.
               10  TARC-YYYY  PIC 9(4).
               10  TARC-MM    PIC 99.
               10  TARC-DD    PIC 99.
           05  TARC-QUANTITY              PIC S9(9) COMP.
           05  TARC-LIEN-FLAG             PIC X.
           05  TARC-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  TARC-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  TARC-EXPIRY-DATE           PIC 9(8).
           05  TARC-EXPIRY-DATE-R REDEFINES TARC-EXPIRY-DATE.
               10  TARC-YYYY  PIC 9(4).
               10  TARC-MM    PIC 99.
               10  TARC-DD    PIC 99.
           05  TARC-REMARKS               PIC X(120).
           05  TARC-STATUS-CODE           PIC X(3).
           05  TARC-CREATED-TS            PIC X(26).
           05  TARC-TREATY-REF            PIC X(12).
           05  TARC-FILLER          PIC X(33).
