      * ==================================================================
      * COPYBOOK : SETB0333 - IBERIA BROKER SETTLEMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SETB0333.
           05  SETB-REC-TYPE        PIC X(2).
           05  SETB-SETTLEMENT-NO         PIC X(12).
           05  SETB-BROKER-REF            PIC X(12).
           05  SETB-PORT-OF-DISCHARGE     PIC X(5).
           05  SETB-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  SETB-QUANTITY              PIC S9(9) COMP.
           05  SETB-UPDATED-TS            PIC X(26).
           05  SETB-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  SETB-CONTACT-EMAIL         PIC X(80).
           05  SETB-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  SETB-APPROVED-FLAG         PIC X.
           05  SETB-LINE-COUNT            PIC S9(9) COMP.
           05  SETB-EXPIRY-DATE           PIC 9(8).
           05  SETB-EXPIRY-DATE-R REDEFINES SETB-EXPIRY-DATE.
               10  SETB-YYYY  PIC 9(4).
               10  SETB-MM    PIC 99.
               10  SETB-DD    PIC 99.
           05  SETB-FILLER          PIC X(31).
