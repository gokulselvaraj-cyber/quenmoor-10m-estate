      * ==================================================================
      * COPYBOOK : INCM016P - APAC MARINE INCIDENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INCM016P.
           05  INCM-REC-TYPE        PIC X(2).
           05  INCM-INCIDENT-NO           PIC X(12).
           05  INCM-MARINE-REF            PIC X(12).
           05  INCM-LINE-COUNT            PIC S9(9) COMP.
           05  INCM-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  INCM-EXPIRY-DATE           PIC 9(8).
           05  INCM-EXPIRY-DATE-R REDEFINES INCM-EXPIRY-DATE.
               10  INCM-YYYY  PIC 9(4).
               10  INCM-MM    PIC 99.
               10  INCM-DD    PIC 99.
           05  INCM-CONTACT-EMAIL         PIC X(80).
           05  INCM-UPDATED-TS            PIC X(26).
           05  INCM-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  INCM-CONTAINER-COUNT       PIC S9(9) COMP.
           05  INCM-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  INCM-BROKER-REF            PIC X(14).
           05  INCM-EFFECTIVE-DATE        PIC 9(8).
           05  INCM-EFFECTIVE-DATE-R REDEFINES INCM-EFFECTIVE-DATE.
               10  INCM-YYYY  PIC 9(4).
               10  INCM-MM    PIC 99.
               10  INCM-DD    PIC 99.
           05  INCM-PRIORITY              PIC S9(9) COMP.
           05  INCM-CREATED-BY            PIC X(12).
           05  INCM-FILLER          PIC X(17).
