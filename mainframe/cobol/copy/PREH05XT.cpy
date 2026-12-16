      * ==================================================================
      * COPYBOOK : PREH05XT - APAC1HULL PREMIUM RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  PREH05XT.
           05  PREH-REC-TYPE        PIC X(2).
           05  PREH-PREMIUM-NO            PIC X(12).
           05  PREH-HULL-REF              PIC X(10).
           05  PREH-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  PREH-BROKER-REF            PIC X(14).
           05  PREH-UPDATED-TS            PIC X(26).
           05  PREH-EFFECTIVE-DATE        PIC 9(8).
           05  PREH-EFFECTIVE-DATE-R REDEFINES PREH-EFFECTIVE-DATE.
               10  PREH-YYYY  PIC 9(4).
               10  PREH-MM    PIC 99.
               10  PREH-DD    PIC 99.
           05  PREH-CREATED-BY            PIC X(12).
           05  PREH-CANCELLED-FLAG        PIC X.
           05  PREH-INSURED-NAME          PIC X(60).
           05  PREH-QUANTITY              PIC S9(9) COMP.
           05  PREH-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  PREH-PRIORITY              PIC S9(9) COMP.
           05  PREH-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  PREH-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  PREH-FILLER          PIC X(33).
