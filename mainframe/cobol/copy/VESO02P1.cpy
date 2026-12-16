      * ==================================================================
      * COPYBOOK : VESO02P1 - NORDIC OFFSHORE VESSEL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  VESO02P1.
           05  VESO-REC-TYPE        PIC X(2).
           05  VESO-VESSEL-NO             PIC X(12).
           05  VESO-OFFSHORE-REF          PIC X(10).
           05  VESO-BROKER-REF            PIC X(14).
           05  VESO-CREATED-BY            PIC X(12).
           05  VESO-VESSEL-NAME           PIC X(40).
           05  VESO-EFFECTIVE-DATE        PIC 9(8).
           05  VESO-EFFECTIVE-DATE-R REDEFINES VESO-EFFECTIVE-DATE.
               10  VESO-YYYY  PIC 9(4).
               10  VESO-MM    PIC 99.
               10  VESO-DD    PIC 99.
           05  VESO-INSURED-NAME          PIC X(60).
           05  VESO-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  VESO-CARGO-CLASS           PIC X(4).
           05  VESO-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  VESO-REMARKS               PIC X(120).
           05  VESO-FILLER          PIC X(29).
