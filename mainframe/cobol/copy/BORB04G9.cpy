      * ==================================================================
      * COPYBOOK : BORB04G9 - LEVANT BROKER BORDEREAU RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  BORB04G9.
           05  BORB-REC-TYPE        PIC X(2).
           05  BORB-BORDEREAU-NO          PIC X(12).
           05  BORB-BROKER-REF            PIC X(12).
           05  BORB-INSURED-NAME          PIC X(60).
           05  BORB-SETTLEMENT-DATE       PIC 9(8).
           05  BORB-SETTLEMENT-DATE-R REDEFINES BORB-SETTLEMENT-DATE.
               10  BORB-YYYY  PIC 9(4).
               10  BORB-MM    PIC 99.
               10  BORB-DD    PIC 99.
           05  BORB-CURRENCY-CODE         PIC X(3).
           05  BORB-CONTAINER-COUNT       PIC S9(9) COMP.
           05  BORB-STATUS-CODE           PIC X(3).
           05  BORB-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  BORB-CANCELLED-FLAG        PIC X.
           05  BORB-UPDATED-TS            PIC X(26).
           05  BORB-PRIORITY              PIC S9(9) COMP.
           05  BORB-FILLER          PIC X(25).
