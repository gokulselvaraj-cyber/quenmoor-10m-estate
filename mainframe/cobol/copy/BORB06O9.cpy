      * ==================================================================
      * COPYBOOK : BORB06O9 - NORDIC1BROKER BORDEREAU RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  BORB06O9.
           05  BORB-REC-TYPE        PIC X(2).
           05  BORB-BORDEREAU-NO          PIC X(12).
           05  BORB-BROKER-REF            PIC X(10).
           05  BORB-CARGO-CLASS           PIC X(4).
           05  BORB-EFFECTIVE-DATE        PIC 9(8).
           05  BORB-EFFECTIVE-DATE-R REDEFINES BORB-EFFECTIVE-DATE.
               10  BORB-YYYY  PIC 9(4).
               10  BORB-MM    PIC 99.
               10  BORB-DD    PIC 99.
           05  BORB-CREATED-BY            PIC X(12).
           05  BORB-VESSEL-NAME           PIC X(40).
           05  BORB-CANCELLED-FLAG        PIC X.
           05  BORB-SETTLEMENT-DATE       PIC 9(8).
           05  BORB-SETTLEMENT-DATE-R REDEFINES BORB-SETTLEMENT-DATE.
               10  BORB-YYYY  PIC 9(4).
               10  BORB-MM    PIC 99.
               10  BORB-DD    PIC 99.
           05  BORB-REMARKS               PIC X(120).
           05  BORB-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  BORB-APPROVED-FLAG         PIC X.
           05  BORB-FILLER          PIC X(25).
