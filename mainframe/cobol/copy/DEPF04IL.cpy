      * ==================================================================
      * COPYBOOK : DEPF04IL - LEVANT FLEET DEPOT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  DEPF04IL.
           05  DEPF-REC-TYPE        PIC X(2).
           05  DEPF-DEPOT-NO              PIC X(12).
           05  DEPF-FLEET-REF             PIC X(16).
           05  DEPF-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  DEPF-PORT-OF-DISCHARGE     PIC X(5).
           05  DEPF-REMARKS               PIC X(120).
           05  DEPF-SURVEYOR-REF          PIC X(12).
           05  DEPF-CONTACT-EMAIL         PIC X(80).
           05  DEPF-CREATED-BY            PIC X(12).
           05  DEPF-EXPIRY-DATE           PIC 9(8).
           05  DEPF-EXPIRY-DATE-R REDEFINES DEPF-EXPIRY-DATE.
               10  DEPF-YYYY  PIC 9(4).
               10  DEPF-MM    PIC 99.
               10  DEPF-DD    PIC 99.
           05  DEPF-CREATED-TS            PIC X(26).
           05  DEPF-INSURED-NAME          PIC X(60).
           05  DEPF-BROKER-REF            PIC X(14).
           05  DEPF-CONTAINER-COUNT       PIC S9(9) COMP.
           05  DEPF-FILLER          PIC X(37).
