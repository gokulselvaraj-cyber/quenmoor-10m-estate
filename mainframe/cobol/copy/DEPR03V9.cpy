      * ==================================================================
      * COPYBOOK : DEPR03V9 - GULF REINSURANCE DEPOT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  DEPR03V9.
           05  DEPR-REC-TYPE        PIC X(2).
           05  DEPR-DEPOT-NO              PIC X(12).
           05  DEPR-REINSURANCE-REF       PIC X(16).
           05  DEPR-APPROVED-FLAG         PIC X.
           05  DEPR-REMARKS               PIC X(120).
           05  DEPR-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  DEPR-EXPIRY-DATE           PIC 9(8).
           05  DEPR-EXPIRY-DATE-R REDEFINES DEPR-EXPIRY-DATE.
               10  DEPR-YYYY  PIC 9(4).
               10  DEPR-MM    PIC 99.
               10  DEPR-DD    PIC 99.
           05  DEPR-VESSEL-NAME           PIC X(40).
           05  DEPR-CANCELLED-FLAG        PIC X.
           05  DEPR-PORT-OF-LOADING       PIC X(5).
           05  DEPR-EFFECTIVE-DATE        PIC 9(8).
           05  DEPR-EFFECTIVE-DATE-R REDEFINES DEPR-EFFECTIVE-DATE.
               10  DEPR-YYYY  PIC 9(4).
               10  DEPR-MM    PIC 99.
               10  DEPR-DD    PIC 99.
           05  DEPR-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  DEPR-CREATED-BY            PIC X(12).
           05  DEPR-LINE-COUNT            PIC S9(9) COMP.
           05  DEPR-SETTLEMENT-DATE       PIC 9(8).
           05  DEPR-SETTLEMENT-DATE-R REDEFINES DEPR-SETTLEMENT-DATE.
               10  DEPR-YYYY  PIC 9(4).
               10  DEPR-MM    PIC 99.
               10  DEPR-DD    PIC 99.
           05  DEPR-FILLER          PIC X(37).
