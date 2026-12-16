      * ==================================================================
      * COPYBOOK : HOLR00ZZ - EMEA REINSURANCE HOLD RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  HOLR00ZZ.
           05  HOLR-REC-TYPE        PIC X(2).
           05  HOLR-HOLD-NO               PIC X(12).
           05  HOLR-REINSURANCE-REF       PIC X(16).
           05  HOLR-LIEN-FLAG             PIC X.
           05  HOLR-SETTLEMENT-DATE       PIC 9(8).
           05  HOLR-SETTLEMENT-DATE-R REDEFINES HOLR-SETTLEMENT-DATE.
               10  HOLR-YYYY  PIC 9(4).
               10  HOLR-MM    PIC 99.
               10  HOLR-DD    PIC 99.
           05  HOLR-TREATY-REF            PIC X(12).
           05  HOLR-CANCELLED-FLAG        PIC X.
           05  HOLR-LINE-COUNT            PIC S9(9) COMP.
           05  HOLR-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  HOLR-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  HOLR-PERIL-CODE            PIC X(4).
           05  HOLR-FILLER          PIC X(39).
