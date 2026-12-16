      * ==================================================================
      * COPYBOOK : HOLF07RB - IBERIA1FLEET HOLD RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  HOLF07RB.
           05  HOLF-REC-TYPE        PIC X(2).
           05  HOLF-HOLD-NO               PIC X(12).
           05  HOLF-FLEET-REF             PIC X(10).
           05  HOLF-PERIL-CODE            PIC X(4).
           05  HOLF-UPDATED-TS            PIC X(26).
           05  HOLF-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  HOLF-EFFECTIVE-DATE        PIC 9(8).
           05  HOLF-EFFECTIVE-DATE-R REDEFINES HOLF-EFFECTIVE-DATE.
               10  HOLF-YYYY  PIC 9(4).
               10  HOLF-MM    PIC 99.
               10  HOLF-DD    PIC 99.
           05  HOLF-BROKER-REF            PIC X(14).
           05  HOLF-CONTAINER-COUNT       PIC S9(9) COMP.
           05  HOLF-CARGO-CLASS           PIC X(4).
           05  HOLF-CONTACT-EMAIL         PIC X(80).
           05  HOLF-APPROVED-FLAG         PIC X.
           05  HOLF-FILLER          PIC X(39).
