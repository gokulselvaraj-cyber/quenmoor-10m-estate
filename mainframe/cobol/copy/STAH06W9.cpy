      * ==================================================================
      * COPYBOOK : STAH06W9 - NORDIC1HULL STATEMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  STAH06W9.
           05  STAH-REC-TYPE        PIC X(2).
           05  STAH-STATEMENT-NO          PIC X(12).
           05  STAH-HULL-REF              PIC X(12).
           05  STAH-QUANTITY              PIC S9(9) COMP.
           05  STAH-CONTACT-EMAIL         PIC X(80).
           05  STAH-CREATED-BY            PIC X(12).
           05  STAH-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  STAH-COUNTRY-CODE          PIC X(2).
           05  STAH-UPDATED-TS            PIC X(26).
           05  STAH-INSURED-NAME          PIC X(60).
           05  STAH-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  STAH-BROKER-REF            PIC X(14).
           05  STAH-EXPIRY-DATE           PIC 9(8).
           05  STAH-EXPIRY-DATE-R REDEFINES STAH-EXPIRY-DATE.
               10  STAH-YYYY  PIC 9(4).
               10  STAH-MM    PIC 99.
               10  STAH-DD    PIC 99.
           05  STAH-EFFECTIVE-DATE        PIC 9(8).
           05  STAH-EFFECTIVE-DATE-R REDEFINES STAH-EFFECTIVE-DATE.
               10  STAH-YYYY  PIC 9(4).
               10  STAH-MM    PIC 99.
               10  STAH-DD    PIC 99.
           05  STAH-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  STAH-FILLER          PIC X(25).
