      * ==================================================================
      * COPYBOOK : COVB02D6 - NORDIC BROKER COVERAGE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  COVB02D6.
           05  COVB-REC-TYPE        PIC X(2).
           05  COVB-COVERAGE-NO           PIC X(12).
           05  COVB-BROKER-REF            PIC X(12).
           05  COVB-PRIORITY              PIC S9(9) COMP.
           05  COVB-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  COVB-TREATY-REF            PIC X(12).
           05  COVB-CREATED-TS            PIC X(26).
           05  COVB-LINE-COUNT            PIC S9(9) COMP.
           05  COVB-CANCELLED-FLAG        PIC X.
           05  COVB-SETTLEMENT-DATE       PIC 9(8).
           05  COVB-SETTLEMENT-DATE-R REDEFINES COVB-SETTLEMENT-DATE.
               10  COVB-YYYY  PIC 9(4).
               10  COVB-MM    PIC 99.
               10  COVB-DD    PIC 99.
           05  COVB-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  COVB-STATUS-CODE           PIC X(3).
           05  COVB-SURVEYOR-REF          PIC X(12).
           05  COVB-FILLER          PIC X(34).
