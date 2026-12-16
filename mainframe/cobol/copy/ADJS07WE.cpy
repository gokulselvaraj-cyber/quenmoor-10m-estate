      * ==================================================================
      * COPYBOOK : ADJS07WE - GULF1STORAGE ADJUSTER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ADJS07WE.
           05  ADJS-REC-TYPE        PIC X(2).
           05  ADJS-ADJUSTER-NO           PIC X(12).
           05  ADJS-STORAGE-REF           PIC X(10).
           05  ADJS-SETTLEMENT-DATE       PIC 9(8).
           05  ADJS-SETTLEMENT-DATE-R REDEFINES ADJS-SETTLEMENT-DATE.
               10  ADJS-YYYY  PIC 9(4).
               10  ADJS-MM    PIC 99.
               10  ADJS-DD    PIC 99.
           05  ADJS-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  ADJS-REMARKS               PIC X(120).
           05  ADJS-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  ADJS-INSURED-NAME          PIC X(60).
           05  ADJS-PORT-OF-DISCHARGE     PIC X(5).
           05  ADJS-LINE-COUNT            PIC S9(9) COMP.
           05  ADJS-UPDATED-TS            PIC X(26).
           05  ADJS-CREATED-TS            PIC X(26).
           05  ADJS-SURVEYOR-REF          PIC X(12).
           05  ADJS-BROKER-REF            PIC X(14).
           05  ADJS-CARGO-CLASS           PIC X(4).
           05  ADJS-FILLER          PIC X(30).
