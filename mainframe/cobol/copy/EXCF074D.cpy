      * ==================================================================
      * COPYBOOK : EXCF074D - NORDIC1FLEET EXCLUSION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  EXCF074D.
           05  EXCF-REC-TYPE        PIC X(2).
           05  EXCF-EXCLUSION-NO          PIC X(12).
           05  EXCF-FLEET-REF             PIC X(10).
           05  EXCF-CARGO-CLASS           PIC X(4).
           05  EXCF-VOYAGE-REF            PIC X(16).
           05  EXCF-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  EXCF-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  EXCF-STATUS-CODE           PIC X(3).
           05  EXCF-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  EXCF-LINE-COUNT            PIC S9(9) COMP.
           05  EXCF-SETTLEMENT-DATE       PIC 9(8).
           05  EXCF-SETTLEMENT-DATE-R REDEFINES EXCF-SETTLEMENT-DATE.
               10  EXCF-YYYY  PIC 9(4).
               10  EXCF-MM    PIC 99.
               10  EXCF-DD    PIC 99.
           05  EXCF-CURRENCY-CODE         PIC X(3).
           05  EXCF-EXPIRY-DATE           PIC 9(8).
           05  EXCF-EXPIRY-DATE-R REDEFINES EXCF-EXPIRY-DATE.
               10  EXCF-YYYY  PIC 9(4).
               10  EXCF-MM    PIC 99.
               10  EXCF-DD    PIC 99.
           05  EXCF-APPROVED-FLAG         PIC X.
           05  EXCF-CANCELLED-FLAG        PIC X.
           05  EXCF-FILLER          PIC X(29).
