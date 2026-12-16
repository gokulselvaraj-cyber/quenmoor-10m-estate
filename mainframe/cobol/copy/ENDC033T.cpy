      * ==================================================================
      * COPYBOOK : ENDC033T - IBERIA CARGO ENDORSEMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ENDC033T.
           05  ENDC-REC-TYPE        PIC X(2).
           05  ENDC-ENDORSEMENT-NO        PIC X(12).
           05  ENDC-CARGO-REF             PIC X(16).
           05  ENDC-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  ENDC-BROKER-REF            PIC X(14).
           05  ENDC-UPDATED-TS            PIC X(26).
           05  ENDC-VOYAGE-REF            PIC X(16).
           05  ENDC-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  ENDC-EXPIRY-DATE           PIC 9(8).
           05  ENDC-EXPIRY-DATE-R REDEFINES ENDC-EXPIRY-DATE.
               10  ENDC-YYYY  PIC 9(4).
               10  ENDC-MM    PIC 99.
               10  ENDC-DD    PIC 99.
           05  ENDC-PRIORITY              PIC S9(9) COMP.
           05  ENDC-REMARKS               PIC X(120).
           05  ENDC-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  ENDC-FILLER          PIC X(33).
