      * ==================================================================
      * COPYBOOK : DEPO07C9 - IBERIA1OFFSHORE DEPOT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  DEPO07C9.
           05  DEPO-REC-TYPE        PIC X(2).
           05  DEPO-DEPOT-NO              PIC X(12).
           05  DEPO-OFFSHORE-REF          PIC X(10).
           05  DEPO-CREATED-TS            PIC X(26).
           05  DEPO-INSURED-NAME          PIC X(60).
           05  DEPO-SURVEYOR-REF          PIC X(12).
           05  DEPO-CREATED-BY            PIC X(12).
           05  DEPO-CARGO-CLASS           PIC X(4).
           05  DEPO-BROKER-REF            PIC X(14).
           05  DEPO-LINE-COUNT            PIC S9(9) COMP.
           05  DEPO-EFFECTIVE-DATE        PIC 9(8).
           05  DEPO-EFFECTIVE-DATE-R REDEFINES DEPO-EFFECTIVE-DATE.
               10  DEPO-YYYY  PIC 9(4).
               10  DEPO-MM    PIC 99.
               10  DEPO-DD    PIC 99.
           05  DEPO-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  DEPO-VOYAGE-REF            PIC X(16).
           05  DEPO-FILLER          PIC X(25).
