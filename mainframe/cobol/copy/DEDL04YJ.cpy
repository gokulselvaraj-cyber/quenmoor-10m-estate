      * ==================================================================
      * COPYBOOK : DEDL04YJ - LEVANT LIABILITY DEDUCTIBLE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  DEDL04YJ.
           05  DEDL-REC-TYPE        PIC X(2).
           05  DEDL-DEDUCTIBLE-NO         PIC X(12).
           05  DEDL-LIABILITY-REF         PIC X(10).
           05  DEDL-CONTACT-EMAIL         PIC X(80).
           05  DEDL-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  DEDL-EFFECTIVE-DATE        PIC 9(8).
           05  DEDL-EFFECTIVE-DATE-R REDEFINES DEDL-EFFECTIVE-DATE.
               10  DEDL-YYYY  PIC 9(4).
               10  DEDL-MM    PIC 99.
               10  DEDL-DD    PIC 99.
           05  DEDL-UPDATED-TS            PIC X(26).
           05  DEDL-VESSEL-NAME           PIC X(40).
           05  DEDL-SETTLEMENT-DATE       PIC 9(8).
           05  DEDL-SETTLEMENT-DATE-R REDEFINES DEDL-SETTLEMENT-DATE.
               10  DEDL-YYYY  PIC 9(4).
               10  DEDL-MM    PIC 99.
               10  DEDL-DD    PIC 99.
           05  DEDL-CARGO-CLASS           PIC X(4).
           05  DEDL-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  DEDL-STATUS-CODE           PIC X(3).
           05  DEDL-PORT-OF-DISCHARGE     PIC X(5).
           05  DEDL-FILLER          PIC X(35).
