      * ==================================================================
      * COPYBOOK : AUDR01P8 - AMER REINSURANCE AUDIT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  AUDR01P8.
           05  AUDR-REC-TYPE        PIC X(2).
           05  AUDR-AUDIT-NO              PIC X(12).
           05  AUDR-REINSURANCE-REF       PIC X(10).
           05  AUDR-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  AUDR-APPROVED-FLAG         PIC X.
           05  AUDR-CREATED-BY            PIC X(12).
           05  AUDR-CURRENCY-CODE         PIC X(3).
           05  AUDR-UPDATED-TS            PIC X(26).
           05  AUDR-LINE-COUNT            PIC S9(9) COMP.
           05  AUDR-CARGO-CLASS           PIC X(4).
           05  AUDR-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  AUDR-TREATY-REF            PIC X(12).
           05  AUDR-VESSEL-NAME           PIC X(40).
           05  AUDR-VOYAGE-REF            PIC X(16).
           05  AUDR-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  AUDR-FILLER          PIC X(36).
