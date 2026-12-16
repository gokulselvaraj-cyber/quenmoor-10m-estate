      * ==================================================================
      * COPYBOOK : INSF02J4 - NORDIC FLEET INSTALMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INSF02J4.
           05  INSF-REC-TYPE        PIC X(2).
           05  INSF-INSTALMENT-NO         PIC X(12).
           05  INSF-FLEET-REF             PIC X(16).
           05  INSF-LINE-COUNT            PIC S9(9) COMP.
           05  INSF-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  INSF-CREATED-TS            PIC X(26).
           05  INSF-CREATED-BY            PIC X(12).
           05  INSF-REMARKS               PIC X(120).
           05  INSF-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  INSF-INSURED-NAME          PIC X(60).
           05  INSF-CONTAINER-COUNT       PIC S9(9) COMP.
           05  INSF-COUNTRY-CODE          PIC X(2).
           05  INSF-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  INSF-FILLER          PIC X(32).
