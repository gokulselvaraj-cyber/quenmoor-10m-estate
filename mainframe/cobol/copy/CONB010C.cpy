      * ==================================================================
      * COPYBOOK : CONB010C - EMEA BROKER CONDITION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CONB010C.
           05  CONB-REC-TYPE        PIC X(2).
           05  CONB-CONDITION-NO          PIC X(12).
           05  CONB-BROKER-REF            PIC X(10).
           05  CONB-REMARKS               PIC X(120).
           05  CONB-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CONB-EFFECTIVE-DATE        PIC 9(8).
           05  CONB-EFFECTIVE-DATE-R REDEFINES CONB-EFFECTIVE-DATE.
               10  CONB-YYYY  PIC 9(4).
               10  CONB-MM    PIC 99.
               10  CONB-DD    PIC 99.
           05  CONB-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  CONB-STATUS-CODE           PIC X(3).
           05  CONB-CANCELLED-FLAG        PIC X.
           05  CONB-SETTLEMENT-DATE       PIC 9(8).
           05  CONB-SETTLEMENT-DATE-R REDEFINES CONB-SETTLEMENT-DATE.
               10  CONB-YYYY  PIC 9(4).
               10  CONB-MM    PIC 99.
               10  CONB-DD    PIC 99.
           05  CONB-FILLER          PIC X(28).
