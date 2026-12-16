      * ==================================================================
      * COPYBOOK : EXCF07OD - IBERIA1FLEET EXCLUSION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  EXCF07OD.
           05  EXCF-REC-TYPE        PIC X(2).
           05  EXCF-EXCLUSION-NO          PIC X(12).
           05  EXCF-FLEET-REF             PIC X(12).
           05  EXCF-CANCELLED-FLAG        PIC X.
           05  EXCF-EXPIRY-DATE           PIC 9(8).
           05  EXCF-EXPIRY-DATE-R REDEFINES EXCF-EXPIRY-DATE.
               10  EXCF-YYYY  PIC 9(4).
               10  EXCF-MM    PIC 99.
               10  EXCF-DD    PIC 99.
           05  EXCF-STATUS-CODE           PIC X(3).
           05  EXCF-UPDATED-TS            PIC X(26).
           05  EXCF-QUANTITY              PIC S9(9) COMP.
           05  EXCF-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  EXCF-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  EXCF-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  EXCF-VOYAGE-REF            PIC X(16).
           05  EXCF-CARGO-CLASS           PIC X(4).
           05  EXCF-PORT-OF-LOADING       PIC X(5).
           05  EXCF-FILLER          PIC X(29).
