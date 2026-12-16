      * ==================================================================
      * COPYBOOK : ENDF05SH - APAC1FLEET ENDORSEMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ENDF05SH.
           05  ENDF-REC-TYPE        PIC X(2).
           05  ENDF-ENDORSEMENT-NO        PIC X(12).
           05  ENDF-FLEET-REF             PIC X(16).
           05  ENDF-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  ENDF-BROKER-REF            PIC X(14).
           05  ENDF-PRIORITY              PIC S9(9) COMP.
           05  ENDF-PORT-OF-DISCHARGE     PIC X(5).
           05  ENDF-CURRENCY-CODE         PIC X(3).
           05  ENDF-PERIL-CODE            PIC X(4).
           05  ENDF-APPROVED-FLAG         PIC X.
           05  ENDF-SETTLEMENT-DATE       PIC 9(8).
           05  ENDF-SETTLEMENT-DATE-R REDEFINES ENDF-SETTLEMENT-DATE.
               10  ENDF-YYYY  PIC 9(4).
               10  ENDF-MM    PIC 99.
               10  ENDF-DD    PIC 99.
           05  ENDF-CARGO-CLASS           PIC X(4).
           05  ENDF-STATUS-CODE           PIC X(3).
           05  ENDF-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  ENDF-FILLER          PIC X(33).
