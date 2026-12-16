      * ==================================================================
      * COPYBOOK : SLIO00VH - EMEA OFFSHORE SLIP RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SLIO00VH.
           05  SLIO-REC-TYPE        PIC X(2).
           05  SLIO-SLIP-NO               PIC X(12).
           05  SLIO-OFFSHORE-REF          PIC X(12).
           05  SLIO-SETTLEMENT-DATE       PIC 9(8).
           05  SLIO-SETTLEMENT-DATE-R REDEFINES SLIO-SETTLEMENT-DATE.
               10  SLIO-YYYY  PIC 9(4).
               10  SLIO-MM    PIC 99.
               10  SLIO-DD    PIC 99.
           05  SLIO-COUNTRY-CODE          PIC X(2).
           05  SLIO-TREATY-REF            PIC X(12).
           05  SLIO-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  SLIO-CONTAINER-COUNT       PIC S9(9) COMP.
           05  SLIO-EFFECTIVE-DATE        PIC 9(8).
           05  SLIO-EFFECTIVE-DATE-R REDEFINES SLIO-EFFECTIVE-DATE.
               10  SLIO-YYYY  PIC 9(4).
               10  SLIO-MM    PIC 99.
               10  SLIO-DD    PIC 99.
           05  SLIO-CARGO-CLASS           PIC X(4).
           05  SLIO-PRIORITY              PIC S9(9) COMP.
           05  SLIO-APPROVED-FLAG         PIC X.
           05  SLIO-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  SLIO-FILLER          PIC X(21).
