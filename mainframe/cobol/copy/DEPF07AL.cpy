      * ==================================================================
      * COPYBOOK : DEPF07AL - IBERIA1FLEET DEPOT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  DEPF07AL.
           05  DEPF-REC-TYPE        PIC X(2).
           05  DEPF-DEPOT-NO              PIC X(12).
           05  DEPF-FLEET-REF             PIC X(16).
           05  DEPF-PRIORITY              PIC S9(9) COMP.
           05  DEPF-CANCELLED-FLAG        PIC X.
           05  DEPF-CONTACT-EMAIL         PIC X(80).
           05  DEPF-REMARKS               PIC X(120).
           05  DEPF-CARGO-CLASS           PIC X(4).
           05  DEPF-EXPIRY-DATE           PIC 9(8).
           05  DEPF-EXPIRY-DATE-R REDEFINES DEPF-EXPIRY-DATE.
               10  DEPF-YYYY  PIC 9(4).
               10  DEPF-MM    PIC 99.
               10  DEPF-DD    PIC 99.
           05  DEPF-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  DEPF-CREATED-TS            PIC X(26).
           05  DEPF-CURRENCY-CODE         PIC X(3).
           05  DEPF-CREATED-BY            PIC X(12).
           05  DEPF-APPROVED-FLAG         PIC X.
           05  DEPF-PORT-OF-DISCHARGE     PIC X(5).
           05  DEPF-FILLER          PIC X(37).
