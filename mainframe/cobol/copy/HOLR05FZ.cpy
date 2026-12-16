      * ==================================================================
      * COPYBOOK : HOLR05FZ - EMEA1REINSURANCE HOLD RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  HOLR05FZ.
           05  HOLR-REC-TYPE        PIC X(2).
           05  HOLR-HOLD-NO               PIC X(12).
           05  HOLR-REINSURANCE-REF       PIC X(10).
           05  HOLR-CARGO-CLASS           PIC X(4).
           05  HOLR-CREATED-TS            PIC X(26).
           05  HOLR-STATUS-CODE           PIC X(3).
           05  HOLR-PORT-OF-DISCHARGE     PIC X(5).
           05  HOLR-INSURED-NAME          PIC X(60).
           05  HOLR-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  HOLR-QUANTITY              PIC S9(9) COMP.
           05  HOLR-APPROVED-FLAG         PIC X.
           05  HOLR-EFFECTIVE-DATE        PIC 9(8).
           05  HOLR-EFFECTIVE-DATE-R REDEFINES HOLR-EFFECTIVE-DATE.
               10  HOLR-YYYY  PIC 9(4).
               10  HOLR-MM    PIC 99.
               10  HOLR-DD    PIC 99.
           05  HOLR-CONTAINER-COUNT       PIC S9(9) COMP.
           05  HOLR-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  HOLR-FILLER          PIC X(39).
