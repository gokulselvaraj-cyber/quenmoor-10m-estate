      * ==================================================================
      * COPYBOOK : JOUC07PE - IBERIA1CARGO JOURNAL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  JOUC07PE.
           05  JOUC-REC-TYPE        PIC X(2).
           05  JOUC-JOURNAL-NO            PIC X(12).
           05  JOUC-CARGO-REF             PIC X(10).
           05  JOUC-SURVEYOR-REF          PIC X(12).
           05  JOUC-UPDATED-TS            PIC X(26).
           05  JOUC-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  JOUC-SETTLEMENT-DATE       PIC 9(8).
           05  JOUC-SETTLEMENT-DATE-R REDEFINES JOUC-SETTLEMENT-DATE.
               10  JOUC-YYYY  PIC 9(4).
               10  JOUC-MM    PIC 99.
               10  JOUC-DD    PIC 99.
           05  JOUC-REMARKS               PIC X(120).
           05  JOUC-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  JOUC-LIEN-FLAG             PIC X.
           05  JOUC-QUANTITY              PIC S9(9) COMP.
           05  JOUC-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  JOUC-BROKER-REF            PIC X(14).
           05  JOUC-INSURED-NAME          PIC X(60).
           05  JOUC-FILLER          PIC X(18).
