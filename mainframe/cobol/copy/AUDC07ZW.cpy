      * ==================================================================
      * COPYBOOK : AUDC07ZW - GULF1CARGO AUDIT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  AUDC07ZW.
           05  AUDC-REC-TYPE        PIC X(2).
           05  AUDC-AUDIT-NO              PIC X(12).
           05  AUDC-CARGO-REF             PIC X(16).
           05  AUDC-PORT-OF-LOADING       PIC X(5).
           05  AUDC-INSURED-NAME          PIC X(60).
           05  AUDC-APPROVED-FLAG         PIC X.
           05  AUDC-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  AUDC-TREATY-REF            PIC X(12).
           05  AUDC-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  AUDC-PERIL-CODE            PIC X(4).
           05  AUDC-UPDATED-TS            PIC X(26).
           05  AUDC-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  AUDC-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  AUDC-FILLER          PIC X(36).
