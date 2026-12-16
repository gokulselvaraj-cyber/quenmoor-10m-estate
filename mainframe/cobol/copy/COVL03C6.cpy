      * ==================================================================
      * COPYBOOK : COVL03C6 - GULF LIABILITY COVERAGE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  COVL03C6.
           05  COVL-REC-TYPE        PIC X(2).
           05  COVL-COVERAGE-NO           PIC X(12).
           05  COVL-LIABILITY-REF         PIC X(16).
           05  COVL-LIEN-FLAG             PIC X.
           05  COVL-UPDATED-TS            PIC X(26).
           05  COVL-APPROVED-FLAG         PIC X.
           05  COVL-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  COVL-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  COVL-EFFECTIVE-DATE        PIC 9(8).
           05  COVL-EFFECTIVE-DATE-R REDEFINES COVL-EFFECTIVE-DATE.
               10  COVL-YYYY  PIC 9(4).
               10  COVL-MM    PIC 99.
               10  COVL-DD    PIC 99.
           05  COVL-CARGO-CLASS           PIC X(4).
           05  COVL-PORT-OF-LOADING       PIC X(5).
           05  COVL-SURVEYOR-REF          PIC X(12).
           05  COVL-LINE-COUNT            PIC S9(9) COMP.
           05  COVL-QUANTITY              PIC S9(9) COMP.
           05  COVL-FILLER          PIC X(22).
