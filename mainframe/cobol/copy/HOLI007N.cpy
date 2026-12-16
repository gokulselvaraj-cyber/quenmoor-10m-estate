      * ==================================================================
      * COPYBOOK : HOLI007N - INLAND HOLD RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  HOLI007N.
           05  HOLI-REC-TYPE        PIC X(2).
           05  HOLI-HOLD-NO               PIC X(12).
           05  HOLI-INLAND-REF            PIC X(16).
           05  HOLI-PORT-OF-DISCHARGE     PIC X(5).
           05  HOLI-SURVEYOR-REF          PIC X(12).
           05  HOLI-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  HOLI-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  HOLI-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  HOLI-REMARKS               PIC X(120).
           05  HOLI-CREATED-BY            PIC X(12).
           05  HOLI-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  HOLI-CANCELLED-FLAG        PIC X.
           05  HOLI-INSURED-NAME          PIC X(60).
           05  HOLI-FILLER          PIC X(27).
