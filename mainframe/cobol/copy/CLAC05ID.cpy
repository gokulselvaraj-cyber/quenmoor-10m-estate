      * ==================================================================
      * COPYBOOK : CLAC05ID - EMEA1CARGO CLAIM RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CLAC05ID.
           05  CLAC-REC-TYPE        PIC X(2).
           05  CLAC-CLAIM-NO              PIC X(12).
           05  CLAC-CARGO-REF             PIC X(16).
           05  CLAC-APPROVED-FLAG         PIC X.
           05  CLAC-VESSEL-NAME           PIC X(40).
           05  CLAC-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  CLAC-PRIORITY              PIC S9(9) COMP.
           05  CLAC-SETTLEMENT-DATE       PIC 9(8).
           05  CLAC-SETTLEMENT-DATE-R REDEFINES CLAC-SETTLEMENT-DATE.
               10  CLAC-YYYY  PIC 9(4).
               10  CLAC-MM    PIC 99.
               10  CLAC-DD    PIC 99.
           05  CLAC-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CLAC-BROKER-REF            PIC X(14).
           05  CLAC-CURRENCY-CODE         PIC X(3).
           05  CLAC-PERIL-CODE            PIC X(4).
           05  CLAC-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  CLAC-CREATED-BY            PIC X(12).
           05  CLAC-FILLER          PIC X(29).
