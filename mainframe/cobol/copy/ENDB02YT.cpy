      * ==================================================================
      * COPYBOOK : ENDB02YT - IBERIA BROKER ENDORSEMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ENDB02YT.
           05  ENDB-REC-TYPE        PIC X(2).
           05  ENDB-ENDORSEMENT-NO        PIC X(12).
           05  ENDB-BROKER-REF            PIC X(16).
           05  ENDB-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  ENDB-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  ENDB-CARGO-CLASS           PIC X(4).
           05  ENDB-VESSEL-NAME           PIC X(40).
           05  ENDB-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  ENDB-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  ENDB-SURVEYOR-REF          PIC X(12).
           05  ENDB-TREATY-REF            PIC X(12).
           05  ENDB-EXPIRY-DATE           PIC 9(8).
           05  ENDB-EXPIRY-DATE-R REDEFINES ENDB-EXPIRY-DATE.
               10  ENDB-YYYY  PIC 9(4).
               10  ENDB-MM    PIC 99.
               10  ENDB-DD    PIC 99.
           05  ENDB-CONTAINER-COUNT       PIC S9(9) COMP.
           05  ENDB-CURRENCY-CODE         PIC X(3).
           05  ENDB-PORT-OF-LOADING       PIC X(5).
           05  ENDB-FILLER          PIC X(21).
