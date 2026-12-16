      * ==================================================================
      * COPYBOOK : LIMT06DQ - AMER1TRANSIT LIMIT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  LIMT06DQ.
           05  LIMT-REC-TYPE        PIC X(2).
           05  LIMT-LIMIT-NO              PIC X(12).
           05  LIMT-TRANSIT-REF           PIC X(16).
           05  LIMT-VOYAGE-REF            PIC X(16).
           05  LIMT-REMARKS               PIC X(120).
           05  LIMT-CREATED-TS            PIC X(26).
           05  LIMT-CURRENCY-CODE         PIC X(3).
           05  LIMT-CANCELLED-FLAG        PIC X.
           05  LIMT-QUANTITY              PIC S9(9) COMP.
           05  LIMT-TREATY-REF            PIC X(12).
           05  LIMT-EFFECTIVE-DATE        PIC 9(8).
           05  LIMT-EFFECTIVE-DATE-R REDEFINES LIMT-EFFECTIVE-DATE.
               10  LIMT-YYYY  PIC 9(4).
               10  LIMT-MM    PIC 99.
               10  LIMT-DD    PIC 99.
           05  LIMT-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  LIMT-FILLER          PIC X(30).
