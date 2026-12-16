      * ==================================================================
      * COPYBOOK : LIMT01DQ - APAC TRANSIT LIMIT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  LIMT01DQ.
           05  LIMT-REC-TYPE        PIC X(2).
           05  LIMT-LIMIT-NO              PIC X(12).
           05  LIMT-TRANSIT-REF           PIC X(10).
           05  LIMT-APPROVED-FLAG         PIC X.
           05  LIMT-CURRENCY-CODE         PIC X(3).
           05  LIMT-SETTLEMENT-DATE       PIC 9(8).
           05  LIMT-SETTLEMENT-DATE-R REDEFINES LIMT-SETTLEMENT-DATE.
               10  LIMT-YYYY  PIC 9(4).
               10  LIMT-MM    PIC 99.
               10  LIMT-DD    PIC 99.
           05  LIMT-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  LIMT-VOYAGE-REF            PIC X(16).
           05  LIMT-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  LIMT-CREATED-TS            PIC X(26).
           05  LIMT-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  LIMT-FILLER          PIC X(30).
