      * ==================================================================
      * COPYBOOK : DEDT07S7 - GULF1TRANSIT DEDUCTIBLE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  DEDT07S7.
           05  DEDT-REC-TYPE        PIC X(2).
           05  DEDT-DEDUCTIBLE-NO         PIC X(12).
           05  DEDT-TRANSIT-REF           PIC X(12).
           05  DEDT-SETTLEMENT-DATE       PIC 9(8).
           05  DEDT-SETTLEMENT-DATE-R REDEFINES DEDT-SETTLEMENT-DATE.
               10  DEDT-YYYY  PIC 9(4).
               10  DEDT-MM    PIC 99.
               10  DEDT-DD    PIC 99.
           05  DEDT-CURRENCY-CODE         PIC X(3).
           05  DEDT-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  DEDT-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  DEDT-LIEN-FLAG             PIC X.
           05  DEDT-CARGO-CLASS           PIC X(4).
           05  DEDT-EXPIRY-DATE           PIC 9(8).
           05  DEDT-EXPIRY-DATE-R REDEFINES DEDT-EXPIRY-DATE.
               10  DEDT-YYYY  PIC 9(4).
               10  DEDT-MM    PIC 99.
               10  DEDT-DD    PIC 99.
           05  DEDT-VOYAGE-REF            PIC X(16).
           05  DEDT-COUNTRY-CODE          PIC X(2).
           05  DEDT-INSURED-NAME          PIC X(60).
           05  DEDT-FILLER          PIC X(23).
