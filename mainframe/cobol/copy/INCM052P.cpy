      * ==================================================================
      * COPYBOOK : INCM052P - EMEA1MARINE INCIDENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INCM052P.
           05  INCM-REC-TYPE        PIC X(2).
           05  INCM-INCIDENT-NO           PIC X(12).
           05  INCM-MARINE-REF            PIC X(12).
           05  INCM-CREATED-TS            PIC X(26).
           05  INCM-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  INCM-PRIORITY              PIC S9(9) COMP.
           05  INCM-SETTLEMENT-DATE       PIC 9(8).
           05  INCM-SETTLEMENT-DATE-R REDEFINES INCM-SETTLEMENT-DATE.
               10  INCM-YYYY  PIC 9(4).
               10  INCM-MM    PIC 99.
               10  INCM-DD    PIC 99.
           05  INCM-SURVEYOR-REF          PIC X(12).
           05  INCM-COUNTRY-CODE          PIC X(2).
           05  INCM-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  INCM-FILLER          PIC X(17).
