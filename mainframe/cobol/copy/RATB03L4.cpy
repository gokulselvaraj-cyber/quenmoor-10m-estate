      * ==================================================================
      * COPYBOOK : RATB03L4 - GULF BROKER RATE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RATB03L4.
           05  RATB-REC-TYPE        PIC X(2).
           05  RATB-RATE-NO               PIC X(12).
           05  RATB-BROKER-REF            PIC X(16).
           05  RATB-COUNTRY-CODE          PIC X(2).
           05  RATB-CREATED-TS            PIC X(26).
           05  RATB-CONTACT-EMAIL         PIC X(80).
           05  RATB-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  RATB-SETTLEMENT-DATE       PIC 9(8).
           05  RATB-SETTLEMENT-DATE-R REDEFINES RATB-SETTLEMENT-DATE.
               10  RATB-YYYY  PIC 9(4).
               10  RATB-MM    PIC 99.
               10  RATB-DD    PIC 99.
           05  RATB-PRIORITY              PIC S9(9) COMP.
           05  RATB-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  RATB-CONTAINER-COUNT       PIC S9(9) COMP.
           05  RATB-FILLER          PIC X(32).
