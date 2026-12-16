      * ==================================================================
      * COPYBOOK : DEDB017J - APAC BROKER DEDUCTIBLE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  DEDB017J.
           05  DEDB-REC-TYPE        PIC X(2).
           05  DEDB-DEDUCTIBLE-NO         PIC X(12).
           05  DEDB-BROKER-REF            PIC X(10).
           05  DEDB-EFFECTIVE-DATE        PIC 9(8).
           05  DEDB-EFFECTIVE-DATE-R REDEFINES DEDB-EFFECTIVE-DATE.
               10  DEDB-YYYY  PIC 9(4).
               10  DEDB-MM    PIC 99.
               10  DEDB-DD    PIC 99.
           05  DEDB-LIEN-FLAG             PIC X.
           05  DEDB-UPDATED-TS            PIC X(26).
           05  DEDB-SETTLEMENT-DATE       PIC 9(8).
           05  DEDB-SETTLEMENT-DATE-R REDEFINES DEDB-SETTLEMENT-DATE.
               10  DEDB-YYYY  PIC 9(4).
               10  DEDB-MM    PIC 99.
               10  DEDB-DD    PIC 99.
           05  DEDB-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  DEDB-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  DEDB-SURVEYOR-REF          PIC X(12).
           05  DEDB-PRIORITY              PIC S9(9) COMP.
           05  DEDB-PORT-OF-DISCHARGE     PIC X(5).
           05  DEDB-CARGO-CLASS           PIC X(4).
           05  DEDB-LINE-COUNT            PIC S9(9) COMP.
           05  DEDB-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  DEDB-FILLER          PIC X(23).
