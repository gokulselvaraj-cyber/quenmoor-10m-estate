      * ==================================================================
      * COPYBOOK : DEDB02BJ - NORDIC BROKER DEDUCTIBLE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  DEDB02BJ.
           05  DEDB-REC-TYPE        PIC X(2).
           05  DEDB-DEDUCTIBLE-NO         PIC X(12).
           05  DEDB-BROKER-REF            PIC X(12).
           05  DEDB-CONTAINER-COUNT       PIC S9(9) COMP.
           05  DEDB-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  DEDB-APPROVED-FLAG         PIC X.
           05  DEDB-CANCELLED-FLAG        PIC X.
           05  DEDB-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  DEDB-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  DEDB-EXPIRY-DATE           PIC 9(8).
           05  DEDB-EXPIRY-DATE-R REDEFINES DEDB-EXPIRY-DATE.
               10  DEDB-YYYY  PIC 9(4).
               10  DEDB-MM    PIC 99.
               10  DEDB-DD    PIC 99.
           05  DEDB-FILLER          PIC X(23).
