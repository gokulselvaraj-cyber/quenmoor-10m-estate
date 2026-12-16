      * ==================================================================
      * COPYBOOK : POLB05F0 - EMEA1BROKER POLICY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  POLB05F0.
           05  POLB-REC-TYPE        PIC X(2).
           05  POLB-POLICY-NO             PIC X(12).
           05  POLB-BROKER-REF            PIC X(16).
           05  POLB-QUANTITY              PIC S9(9) COMP.
           05  POLB-CANCELLED-FLAG        PIC X.
           05  POLB-CURRENCY-CODE         PIC X(3).
           05  POLB-REMARKS               PIC X(120).
           05  POLB-SETTLEMENT-DATE       PIC 9(8).
           05  POLB-SETTLEMENT-DATE-R REDEFINES POLB-SETTLEMENT-DATE.
               10  POLB-YYYY  PIC 9(4).
               10  POLB-MM    PIC 99.
               10  POLB-DD    PIC 99.
           05  POLB-LINE-COUNT            PIC S9(9) COMP.
           05  POLB-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  POLB-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  POLB-CONTACT-EMAIL         PIC X(80).
           05  POLB-FILLER          PIC X(28).
