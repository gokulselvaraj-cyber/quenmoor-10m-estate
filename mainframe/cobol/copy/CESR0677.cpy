      * ==================================================================
      * COPYBOOK : CESR0677 - AMER1REINSURANCE CESSION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CESR0677.
           05  CESR-REC-TYPE        PIC X(2).
           05  CESR-CESSION-NO            PIC X(12).
           05  CESR-REINSURANCE-REF       PIC X(16).
           05  CESR-TREATY-REF            PIC X(12).
           05  CESR-COUNTRY-CODE          PIC X(2).
           05  CESR-LINE-COUNT            PIC S9(9) COMP.
           05  CESR-CURRENCY-CODE         PIC X(3).
           05  CESR-CARGO-CLASS           PIC X(4).
           05  CESR-SETTLEMENT-DATE       PIC 9(8).
           05  CESR-SETTLEMENT-DATE-R REDEFINES CESR-SETTLEMENT-DATE.
               10  CESR-YYYY  PIC 9(4).
               10  CESR-MM    PIC 99.
               10  CESR-DD    PIC 99.
           05  CESR-CANCELLED-FLAG        PIC X.
           05  CESR-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CESR-FILLER          PIC X(35).
