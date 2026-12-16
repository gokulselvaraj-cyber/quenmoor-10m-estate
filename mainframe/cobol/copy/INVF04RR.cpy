      * ==================================================================
      * COPYBOOK : INVF04RR - LEVANT FLEET INVOICE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INVF04RR.
           05  INVF-REC-TYPE        PIC X(2).
           05  INVF-INVOICE-NO            PIC X(12).
           05  INVF-FLEET-REF             PIC X(10).
           05  INVF-TREATY-REF            PIC X(12).
           05  INVF-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  INVF-CARGO-CLASS           PIC X(4).
           05  INVF-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  INVF-LINE-COUNT            PIC S9(9) COMP.
           05  INVF-CREATED-BY            PIC X(12).
           05  INVF-REMARKS               PIC X(120).
           05  INVF-UPDATED-TS            PIC X(26).
           05  INVF-EFFECTIVE-DATE        PIC 9(8).
           05  INVF-EFFECTIVE-DATE-R REDEFINES INVF-EFFECTIVE-DATE.
               10  INVF-YYYY  PIC 9(4).
               10  INVF-MM    PIC 99.
               10  INVF-DD    PIC 99.
           05  INVF-PORT-OF-LOADING       PIC X(5).
           05  INVF-INSURED-NAME          PIC X(60).
           05  INVF-FILLER          PIC X(31).
