      * ==================================================================
      * COPYBOOK : BINO07L4 - IBERIA1OFFSHORE BINDER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  BINO07L4.
           05  BINO-REC-TYPE        PIC X(2).
           05  BINO-BINDER-NO             PIC X(12).
           05  BINO-OFFSHORE-REF          PIC X(10).
           05  BINO-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  BINO-EFFECTIVE-DATE        PIC 9(8).
           05  BINO-EFFECTIVE-DATE-R REDEFINES BINO-EFFECTIVE-DATE.
               10  BINO-YYYY  PIC 9(4).
               10  BINO-MM    PIC 99.
               10  BINO-DD    PIC 99.
           05  BINO-CREATED-TS            PIC X(26).
           05  BINO-EXPIRY-DATE           PIC 9(8).
           05  BINO-EXPIRY-DATE-R REDEFINES BINO-EXPIRY-DATE.
               10  BINO-YYYY  PIC 9(4).
               10  BINO-MM    PIC 99.
               10  BINO-DD    PIC 99.
           05  BINO-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  BINO-PORT-OF-LOADING       PIC X(5).
           05  BINO-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  BINO-BROKER-REF            PIC X(14).
           05  BINO-FILLER          PIC X(32).
