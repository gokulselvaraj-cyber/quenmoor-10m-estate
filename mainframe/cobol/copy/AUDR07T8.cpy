      * ==================================================================
      * COPYBOOK : AUDR07T8 - GULF1REINSURANCE AUDIT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  AUDR07T8.
           05  AUDR-REC-TYPE        PIC X(2).
           05  AUDR-AUDIT-NO              PIC X(12).
           05  AUDR-REINSURANCE-REF       PIC X(12).
           05  AUDR-TREATY-REF            PIC X(12).
           05  AUDR-QUANTITY              PIC S9(9) COMP.
           05  AUDR-SURVEYOR-REF          PIC X(12).
           05  AUDR-PORT-OF-DISCHARGE     PIC X(5).
           05  AUDR-CANCELLED-FLAG        PIC X.
           05  AUDR-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  AUDR-PERIL-CODE            PIC X(4).
           05  AUDR-CARGO-CLASS           PIC X(4).
           05  AUDR-CURRENCY-CODE         PIC X(3).
           05  AUDR-INSURED-NAME          PIC X(60).
           05  AUDR-FILLER          PIC X(36).
