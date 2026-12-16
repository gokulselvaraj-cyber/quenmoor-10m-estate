      * ==================================================================
      * COPYBOOK : CERP00AN - PROJECT CERTIFICATE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CERP00AN.
           05  CERP-REC-TYPE        PIC X(2).
           05  CERP-CERTIFICATE-NO        PIC X(12).
           05  CERP-PROJECT-REF           PIC X(12).
           05  CERP-UPDATED-TS            PIC X(26).
           05  CERP-PORT-OF-LOADING       PIC X(5).
           05  CERP-PRIORITY              PIC S9(9) COMP.
           05  CERP-APPROVED-FLAG         PIC X.
           05  CERP-CARGO-CLASS           PIC X(4).
           05  CERP-SETTLEMENT-DATE       PIC 9(8).
           05  CERP-SETTLEMENT-DATE-R REDEFINES CERP-SETTLEMENT-DATE.
               10  CERP-YYYY  PIC 9(4).
               10  CERP-MM    PIC 99.
               10  CERP-DD    PIC 99.
           05  CERP-CONTAINER-COUNT       PIC S9(9) COMP.
           05  CERP-CURRENCY-CODE         PIC X(3).
           05  CERP-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  CERP-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  CERP-COUNTRY-CODE          PIC X(2).
           05  CERP-FILLER          PIC X(39).
