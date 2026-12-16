      * ==================================================================
      * COPYBOOK : RENO06F5 - AMER1OFFSHORE RENEWAL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RENO06F5.
           05  RENO-REC-TYPE        PIC X(2).
           05  RENO-RENEWAL-NO            PIC X(12).
           05  RENO-OFFSHORE-REF          PIC X(12).
           05  RENO-TREATY-REF            PIC X(12).
           05  RENO-CONTAINER-COUNT       PIC S9(9) COMP.
           05  RENO-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  RENO-PERIL-CODE            PIC X(4).
           05  RENO-CARGO-CLASS           PIC X(4).
           05  RENO-APPROVED-FLAG         PIC X.
           05  RENO-COUNTRY-CODE          PIC X(2).
           05  RENO-UPDATED-TS            PIC X(26).
           05  RENO-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  RENO-VESSEL-NAME           PIC X(40).
           05  RENO-SETTLEMENT-DATE       PIC 9(8).
           05  RENO-SETTLEMENT-DATE-R REDEFINES RENO-SETTLEMENT-DATE.
               10  RENO-YYYY  PIC 9(4).
               10  RENO-MM    PIC 99.
               10  RENO-DD    PIC 99.
           05  RENO-PRIORITY              PIC S9(9) COMP.
           05  RENO-FILLER          PIC X(33).
