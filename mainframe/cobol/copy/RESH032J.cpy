      * ==================================================================
      * COPYBOOK : RESH032J - IBERIA HULL RESERVE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RESH032J.
           05  RESH-REC-TYPE        PIC X(2).
           05  RESH-RESERVE-NO            PIC X(12).
           05  RESH-HULL-REF              PIC X(12).
           05  RESH-VOYAGE-REF            PIC X(16).
           05  RESH-CONTACT-EMAIL         PIC X(80).
           05  RESH-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  RESH-EXPIRY-DATE           PIC 9(8).
           05  RESH-EXPIRY-DATE-R REDEFINES RESH-EXPIRY-DATE.
               10  RESH-YYYY  PIC 9(4).
               10  RESH-MM    PIC 99.
               10  RESH-DD    PIC 99.
           05  RESH-EFFECTIVE-DATE        PIC 9(8).
           05  RESH-EFFECTIVE-DATE-R REDEFINES RESH-EFFECTIVE-DATE.
               10  RESH-YYYY  PIC 9(4).
               10  RESH-MM    PIC 99.
               10  RESH-DD    PIC 99.
           05  RESH-COUNTRY-CODE          PIC X(2).
           05  RESH-CONTAINER-COUNT       PIC S9(9) COMP.
           05  RESH-UPDATED-TS            PIC X(26).
           05  RESH-FILLER          PIC X(35).
