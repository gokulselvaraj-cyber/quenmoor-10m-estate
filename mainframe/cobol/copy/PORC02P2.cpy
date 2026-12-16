      * ==================================================================
      * COPYBOOK : PORC02P2 - NORDIC CARGO PORT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  PORC02P2.
           05  PORC-REC-TYPE        PIC X(2).
           05  PORC-PORT-NO               PIC X(12).
           05  PORC-CARGO-REF             PIC X(16).
           05  PORC-EXPIRY-DATE           PIC 9(8).
           05  PORC-EXPIRY-DATE-R REDEFINES PORC-EXPIRY-DATE.
               10  PORC-YYYY  PIC 9(4).
               10  PORC-MM    PIC 99.
               10  PORC-DD    PIC 99.
           05  PORC-QUANTITY              PIC S9(9) COMP.
           05  PORC-CURRENCY-CODE         PIC X(3).
           05  PORC-STATUS-CODE           PIC X(3).
           05  PORC-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  PORC-REMARKS               PIC X(120).
           05  PORC-CREATED-BY            PIC X(12).
           05  PORC-PRIORITY              PIC S9(9) COMP.
           05  PORC-PORT-OF-LOADING       PIC X(5).
           05  PORC-FILLER          PIC X(30).
