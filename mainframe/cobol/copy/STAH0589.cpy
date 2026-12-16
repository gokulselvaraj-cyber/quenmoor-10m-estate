      * ==================================================================
      * COPYBOOK : STAH0589 - EMEA1HULL STATEMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  STAH0589.
           05  STAH-REC-TYPE        PIC X(2).
           05  STAH-STATEMENT-NO          PIC X(12).
           05  STAH-HULL-REF              PIC X(12).
           05  STAH-SETTLEMENT-DATE       PIC 9(8).
           05  STAH-SETTLEMENT-DATE-R REDEFINES STAH-SETTLEMENT-DATE.
               10  STAH-YYYY  PIC 9(4).
               10  STAH-MM    PIC 99.
               10  STAH-DD    PIC 99.
           05  STAH-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  STAH-INSURED-NAME          PIC X(60).
           05  STAH-CONTAINER-COUNT       PIC S9(9) COMP.
           05  STAH-CONTACT-EMAIL         PIC X(80).
           05  STAH-CURRENCY-CODE         PIC X(3).
           05  STAH-PRIORITY              PIC S9(9) COMP.
           05  STAH-CANCELLED-FLAG        PIC X.
           05  STAH-FILLER          PIC X(25).
