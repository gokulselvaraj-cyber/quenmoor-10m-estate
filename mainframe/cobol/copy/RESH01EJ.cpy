      * ==================================================================
      * COPYBOOK : RESH01EJ - APAC HULL RESERVE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RESH01EJ.
           05  RESH-REC-TYPE        PIC X(2).
           05  RESH-RESERVE-NO            PIC X(12).
           05  RESH-HULL-REF              PIC X(12).
           05  RESH-UPDATED-TS            PIC X(26).
           05  RESH-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  RESH-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  RESH-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  RESH-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  RESH-CANCELLED-FLAG        PIC X.
           05  RESH-EFFECTIVE-DATE        PIC 9(8).
           05  RESH-EFFECTIVE-DATE-R REDEFINES RESH-EFFECTIVE-DATE.
               10  RESH-YYYY  PIC 9(4).
               10  RESH-MM    PIC 99.
               10  RESH-DD    PIC 99.
           05  RESH-FILLER          PIC X(35).
