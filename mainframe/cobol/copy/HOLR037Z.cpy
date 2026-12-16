      * ==================================================================
      * COPYBOOK : HOLR037Z - IBERIA REINSURANCE HOLD RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  HOLR037Z.
           05  HOLR-REC-TYPE        PIC X(2).
           05  HOLR-HOLD-NO               PIC X(12).
           05  HOLR-REINSURANCE-REF       PIC X(10).
           05  HOLR-EXPIRY-DATE           PIC 9(8).
           05  HOLR-EXPIRY-DATE-R REDEFINES HOLR-EXPIRY-DATE.
               10  HOLR-YYYY  PIC 9(4).
               10  HOLR-MM    PIC 99.
               10  HOLR-DD    PIC 99.
           05  HOLR-PORT-OF-DISCHARGE     PIC X(5).
           05  HOLR-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  HOLR-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  HOLR-CREATED-BY            PIC X(12).
           05  HOLR-CURRENCY-CODE         PIC X(3).
           05  HOLR-CREATED-TS            PIC X(26).
           05  HOLR-LINE-COUNT            PIC S9(9) COMP.
           05  HOLR-QUANTITY              PIC S9(9) COMP.
           05  HOLR-VESSEL-NAME           PIC X(40).
           05  HOLR-FILLER          PIC X(39).
