      * ==================================================================
      * COPYBOOK : CESH01FJ - APAC HULL CESSION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CESH01FJ.
           05  CESH-REC-TYPE        PIC X(2).
           05  CESH-CESSION-NO            PIC X(12).
           05  CESH-HULL-REF              PIC X(12).
           05  CESH-CREATED-BY            PIC X(12).
           05  CESH-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  CESH-PORT-OF-LOADING       PIC X(5).
           05  CESH-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CESH-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  CESH-SURVEYOR-REF          PIC X(12).
           05  CESH-PERIL-CODE            PIC X(4).
           05  CESH-CARGO-CLASS           PIC X(4).
           05  CESH-SETTLEMENT-DATE       PIC 9(8).
           05  CESH-SETTLEMENT-DATE-R REDEFINES CESH-SETTLEMENT-DATE.
               10  CESH-YYYY  PIC 9(4).
               10  CESH-MM    PIC 99.
               10  CESH-DD    PIC 99.
           05  CESH-CANCELLED-FLAG        PIC X.
           05  CESH-LINE-COUNT            PIC S9(9) COMP.
           05  CESH-FILLER          PIC X(23).
