      * ==================================================================
      * COPYBOOK : EXPM07HL - IBERIA1MARINE EXPOSURE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  EXPM07HL.
           05  EXPM-REC-TYPE        PIC X(2).
           05  EXPM-EXPOSURE-NO           PIC X(12).
           05  EXPM-MARINE-REF            PIC X(10).
           05  EXPM-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  EXPM-REMARKS               PIC X(120).
           05  EXPM-PORT-OF-DISCHARGE     PIC X(5).
           05  EXPM-CREATED-BY            PIC X(12).
           05  EXPM-CARGO-CLASS           PIC X(4).
           05  EXPM-SURVEYOR-REF          PIC X(12).
           05  EXPM-CONTAINER-COUNT       PIC S9(9) COMP.
           05  EXPM-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  EXPM-PRIORITY              PIC S9(9) COMP.
           05  EXPM-EXPIRY-DATE           PIC 9(8).
           05  EXPM-EXPIRY-DATE-R REDEFINES EXPM-EXPIRY-DATE.
               10  EXPM-YYYY  PIC 9(4).
               10  EXPM-MM    PIC 99.
               10  EXPM-DD    PIC 99.
           05  EXPM-INSURED-NAME          PIC X(60).
           05  EXPM-FILLER          PIC X(25).
