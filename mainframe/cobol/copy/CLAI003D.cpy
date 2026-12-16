      * ==================================================================
      * COPYBOOK : CLAI003D - INLAND CLAIM RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CLAI003D.
           05  CLAI-REC-TYPE        PIC X(2).
           05  CLAI-CLAIM-NO              PIC X(12).
           05  CLAI-INLAND-REF            PIC X(12).
           05  CLAI-EFFECTIVE-DATE        PIC 9(8).
           05  CLAI-EFFECTIVE-DATE-R REDEFINES CLAI-EFFECTIVE-DATE.
               10  CLAI-YYYY  PIC 9(4).
               10  CLAI-MM    PIC 99.
               10  CLAI-DD    PIC 99.
           05  CLAI-CREATED-TS            PIC X(26).
           05  CLAI-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  CLAI-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  CLAI-TREATY-REF            PIC X(12).
           05  CLAI-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  CLAI-LINE-COUNT            PIC S9(9) COMP.
           05  CLAI-SETTLEMENT-DATE       PIC 9(8).
           05  CLAI-SETTLEMENT-DATE-R REDEFINES CLAI-SETTLEMENT-DATE.
               10  CLAI-YYYY  PIC 9(4).
               10  CLAI-MM    PIC 99.
               10  CLAI-DD    PIC 99.
           05  CLAI-PERIL-CODE            PIC X(4).
           05  CLAI-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CLAI-REMARKS               PIC X(120).
           05  CLAI-FILLER          PIC X(17).
