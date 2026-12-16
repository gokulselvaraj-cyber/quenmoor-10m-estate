      * ==================================================================
      * COPYBOOK : LINL051I - EMEA1LIABILITY LINESLIP RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  LINL051I.
           05  LINL-REC-TYPE        PIC X(2).
           05  LINL-LINESLIP-NO           PIC X(12).
           05  LINL-LIABILITY-REF         PIC X(16).
           05  LINL-INSURED-NAME          PIC X(60).
           05  LINL-CREATED-BY            PIC X(12).
           05  LINL-VOYAGE-REF            PIC X(16).
           05  LINL-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  LINL-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  LINL-PERIL-CODE            PIC X(4).
           05  LINL-CARGO-CLASS           PIC X(4).
           05  LINL-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  LINL-REMARKS               PIC X(120).
           05  LINL-VESSEL-NAME           PIC X(40).
           05  LINL-APPROVED-FLAG         PIC X.
           05  LINL-SETTLEMENT-DATE       PIC 9(8).
           05  LINL-SETTLEMENT-DATE-R REDEFINES LINL-SETTLEMENT-DATE.
               10  LINL-YYYY  PIC 9(4).
               10  LINL-MM    PIC 99.
               10  LINL-DD    PIC 99.
           05  LINL-FILLER          PIC X(22).
