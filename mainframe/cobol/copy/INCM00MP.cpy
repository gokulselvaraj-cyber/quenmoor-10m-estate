      * ==================================================================
      * COPYBOOK : INCM00MP - EMEA MARINE INCIDENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INCM00MP.
           05  INCM-REC-TYPE        PIC X(2).
           05  INCM-INCIDENT-NO           PIC X(12).
           05  INCM-MARINE-REF            PIC X(10).
           05  INCM-APPROVED-FLAG         PIC X.
           05  INCM-CANCELLED-FLAG        PIC X.
           05  INCM-INSURED-NAME          PIC X(60).
           05  INCM-CREATED-TS            PIC X(26).
           05  INCM-CONTACT-EMAIL         PIC X(80).
           05  INCM-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  INCM-SETTLEMENT-DATE       PIC 9(8).
           05  INCM-SETTLEMENT-DATE-R REDEFINES INCM-SETTLEMENT-DATE.
               10  INCM-YYYY  PIC 9(4).
               10  INCM-MM    PIC 99.
               10  INCM-DD    PIC 99.
           05  INCM-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  INCM-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  INCM-FILLER          PIC X(17).
