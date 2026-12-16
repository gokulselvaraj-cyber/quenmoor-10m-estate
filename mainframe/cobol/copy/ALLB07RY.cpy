      * ==================================================================
      * COPYBOOK : ALLB07RY - IBERIA1BROKER ALLOCATION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ALLB07RY.
           05  ALLB-REC-TYPE        PIC X(2).
           05  ALLB-ALLOCATION-NO         PIC X(12).
           05  ALLB-BROKER-REF            PIC X(16).
           05  ALLB-REMARKS               PIC X(120).
           05  ALLB-CANCELLED-FLAG        PIC X.
           05  ALLB-SETTLEMENT-DATE       PIC 9(8).
           05  ALLB-SETTLEMENT-DATE-R REDEFINES ALLB-SETTLEMENT-DATE.
               10  ALLB-YYYY  PIC 9(4).
               10  ALLB-MM    PIC 99.
               10  ALLB-DD    PIC 99.
           05  ALLB-QUANTITY              PIC S9(9) COMP.
           05  ALLB-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  ALLB-CARGO-CLASS           PIC X(4).
           05  ALLB-COUNTRY-CODE          PIC X(2).
           05  ALLB-FILLER          PIC X(38).
