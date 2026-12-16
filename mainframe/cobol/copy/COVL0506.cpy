      * ==================================================================
      * COPYBOOK : COVL0506 - EMEA1LIABILITY COVERAGE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  COVL0506.
           05  COVL-REC-TYPE        PIC X(2).
           05  COVL-COVERAGE-NO           PIC X(12).
           05  COVL-LIABILITY-REF         PIC X(12).
           05  COVL-COUNTRY-CODE          PIC X(2).
           05  COVL-STATUS-CODE           PIC X(3).
           05  COVL-VESSEL-NAME           PIC X(40).
           05  COVL-SETTLEMENT-DATE       PIC 9(8).
           05  COVL-SETTLEMENT-DATE-R REDEFINES COVL-SETTLEMENT-DATE.
               10  COVL-YYYY  PIC 9(4).
               10  COVL-MM    PIC 99.
               10  COVL-DD    PIC 99.
           05  COVL-CONTACT-EMAIL         PIC X(80).
           05  COVL-PRIORITY              PIC S9(9) COMP.
           05  COVL-SURVEYOR-REF          PIC X(12).
           05  COVL-CARGO-CLASS           PIC X(4).
           05  COVL-TREATY-REF            PIC X(12).
           05  COVL-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  COVL-FILLER          PIC X(22).
