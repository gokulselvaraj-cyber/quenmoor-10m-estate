      * ==================================================================
      * COPYBOOK : INSC04AG - BALTIC CARGO INSTALMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INSC04AG.
           05  INSC-REC-TYPE        PIC X(2).
           05  INSC-INSTALMENT-NO         PIC X(12).
           05  INSC-CARGO-REF             PIC X(10).
           05  INSC-STATUS-CODE           PIC X(3).
           05  INSC-REMARKS               PIC X(120).
           05  INSC-SETTLEMENT-DATE       PIC 9(8).
           05  INSC-SETTLEMENT-DATE-R REDEFINES INSC-SETTLEMENT-DATE.
               10  INSC-YYYY  PIC 9(4).
               10  INSC-MM    PIC 99.
               10  INSC-DD    PIC 99.
           05  INSC-CARGO-CLASS           PIC X(4).
           05  INSC-INSURED-NAME          PIC X(60).
           05  INSC-BROKER-REF            PIC X(14).
           05  INSC-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  INSC-APPROVED-FLAG         PIC X.
           05  INSC-FILLER          PIC X(32).
