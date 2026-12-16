      * ==================================================================
      * COPYBOOK : CANF07FU - IBERIA1FLEET CANCELLATION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CANF07FU.
           05  CANF-REC-TYPE        PIC X(2).
           05  CANF-CANCELLATION-NO       PIC X(12).
           05  CANF-FLEET-REF             PIC X(10).
           05  CANF-LIEN-FLAG             PIC X.
           05  CANF-VESSEL-NAME           PIC X(40).
           05  CANF-INSURED-NAME          PIC X(60).
           05  CANF-UPDATED-TS            PIC X(26).
           05  CANF-EFFECTIVE-DATE        PIC 9(8).
           05  CANF-EFFECTIVE-DATE-R REDEFINES CANF-EFFECTIVE-DATE.
               10  CANF-YYYY  PIC 9(4).
               10  CANF-MM    PIC 99.
               10  CANF-DD    PIC 99.
           05  CANF-CANCELLED-FLAG        PIC X.
           05  CANF-REMARKS               PIC X(120).
           05  CANF-CONTAINER-COUNT       PIC S9(9) COMP.
           05  CANF-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  CANF-FILLER          PIC X(34).
