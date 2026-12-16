      * ==================================================================
      * COPYBOOK : HOLC03EN - GULF CARGO HOLD RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  HOLC03EN.
           05  HOLC-REC-TYPE        PIC X(2).
           05  HOLC-HOLD-NO               PIC X(12).
           05  HOLC-CARGO-REF             PIC X(12).
           05  HOLC-APPROVED-FLAG         PIC X.
           05  HOLC-SETTLEMENT-DATE       PIC 9(8).
           05  HOLC-SETTLEMENT-DATE-R REDEFINES HOLC-SETTLEMENT-DATE.
               10  HOLC-YYYY  PIC 9(4).
               10  HOLC-MM    PIC 99.
               10  HOLC-DD    PIC 99.
           05  HOLC-PRIORITY              PIC S9(9) COMP.
           05  HOLC-CONTACT-EMAIL         PIC X(80).
           05  HOLC-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  HOLC-UPDATED-TS            PIC X(26).
           05  HOLC-PORT-OF-DISCHARGE     PIC X(5).
           05  HOLC-VOYAGE-REF            PIC X(16).
           05  HOLC-CREATED-BY            PIC X(12).
           05  HOLC-FILLER          PIC X(39).
