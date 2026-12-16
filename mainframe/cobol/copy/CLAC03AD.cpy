      * ==================================================================
      * COPYBOOK : CLAC03AD - IBERIA CARGO CLAIM RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CLAC03AD.
           05  CLAC-REC-TYPE        PIC X(2).
           05  CLAC-CLAIM-NO              PIC X(12).
           05  CLAC-CARGO-REF             PIC X(12).
           05  CLAC-INSURED-NAME          PIC X(60).
           05  CLAC-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  CLAC-CREATED-TS            PIC X(26).
           05  CLAC-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CLAC-STATUS-CODE           PIC X(3).
           05  CLAC-UPDATED-TS            PIC X(26).
           05  CLAC-VESSEL-NAME           PIC X(40).
           05  CLAC-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  CLAC-EFFECTIVE-DATE        PIC 9(8).
           05  CLAC-EFFECTIVE-DATE-R REDEFINES CLAC-EFFECTIVE-DATE.
               10  CLAC-YYYY  PIC 9(4).
               10  CLAC-MM    PIC 99.
               10  CLAC-DD    PIC 99.
           05  CLAC-CREATED-BY            PIC X(12).
           05  CLAC-EXPIRY-DATE           PIC 9(8).
           05  CLAC-EXPIRY-DATE-R REDEFINES CLAC-EXPIRY-DATE.
               10  CLAC-YYYY  PIC 9(4).
               10  CLAC-MM    PIC 99.
               10  CLAC-DD    PIC 99.
           05  CLAC-FILLER          PIC X(29).
