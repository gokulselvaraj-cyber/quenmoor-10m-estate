      * ==================================================================
      * COPYBOOK : RESR01Q7 - AMER REINSURANCE RESERVE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RESR01Q7.
           05  RESR-REC-TYPE        PIC X(2).
           05  RESR-RESERVE-NO            PIC X(12).
           05  RESR-REINSURANCE-REF       PIC X(16).
           05  RESR-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  RESR-EXPIRY-DATE           PIC 9(8).
           05  RESR-EXPIRY-DATE-R REDEFINES RESR-EXPIRY-DATE.
               10  RESR-YYYY  PIC 9(4).
               10  RESR-MM    PIC 99.
               10  RESR-DD    PIC 99.
           05  RESR-LINE-COUNT            PIC S9(9) COMP.
           05  RESR-INSURED-NAME          PIC X(60).
           05  RESR-CANCELLED-FLAG        PIC X.
           05  RESR-CURRENCY-CODE         PIC X(3).
           05  RESR-SURVEYOR-REF          PIC X(12).
           05  RESR-CARGO-CLASS           PIC X(4).
           05  RESR-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  RESR-FILLER          PIC X(23).
