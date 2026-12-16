      * ==================================================================
      * COPYBOOK : DEPF07UL - GULF1FLEET DEPOT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  DEPF07UL.
           05  DEPF-REC-TYPE        PIC X(2).
           05  DEPF-DEPOT-NO              PIC X(12).
           05  DEPF-FLEET-REF             PIC X(10).
           05  DEPF-APPROVED-FLAG         PIC X.
           05  DEPF-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  DEPF-PRIORITY              PIC S9(9) COMP.
           05  DEPF-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  DEPF-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  DEPF-CREATED-TS            PIC X(26).
           05  DEPF-REMARKS               PIC X(120).
           05  DEPF-INSURED-NAME          PIC X(60).
           05  DEPF-SETTLEMENT-DATE       PIC 9(8).
           05  DEPF-SETTLEMENT-DATE-R REDEFINES DEPF-SETTLEMENT-DATE.
               10  DEPF-YYYY  PIC 9(4).
               10  DEPF-MM    PIC 99.
               10  DEPF-DD    PIC 99.
           05  DEPF-COUNTRY-CODE          PIC X(2).
           05  DEPF-CONTAINER-COUNT       PIC S9(9) COMP.
           05  DEPF-CONTACT-EMAIL         PIC X(80).
           05  DEPF-FILLER          PIC X(37).
