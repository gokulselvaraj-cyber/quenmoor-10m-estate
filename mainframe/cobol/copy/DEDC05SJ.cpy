      * ==================================================================
      * COPYBOOK : DEDC05SJ - APAC1CARGO DEDUCTIBLE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  DEDC05SJ.
           05  DEDC-REC-TYPE        PIC X(2).
           05  DEDC-DEDUCTIBLE-NO         PIC X(12).
           05  DEDC-CARGO-REF             PIC X(16).
           05  DEDC-VESSEL-NAME           PIC X(40).
           05  DEDC-SURVEYOR-REF          PIC X(12).
           05  DEDC-CONTAINER-COUNT       PIC S9(9) COMP.
           05  DEDC-STATUS-CODE           PIC X(3).
           05  DEDC-EXPIRY-DATE           PIC 9(8).
           05  DEDC-EXPIRY-DATE-R REDEFINES DEDC-EXPIRY-DATE.
               10  DEDC-YYYY  PIC 9(4).
               10  DEDC-MM    PIC 99.
               10  DEDC-DD    PIC 99.
           05  DEDC-BROKER-REF            PIC X(14).
           05  DEDC-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  DEDC-INSURED-NAME          PIC X(60).
           05  DEDC-CURRENCY-CODE         PIC X(3).
           05  DEDC-QUANTITY              PIC S9(9) COMP.
           05  DEDC-FILLER          PIC X(35).
