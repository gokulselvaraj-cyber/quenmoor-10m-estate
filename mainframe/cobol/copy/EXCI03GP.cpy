      * ==================================================================
      * COPYBOOK : EXCI03GP - GULF INLAND EXCLUSION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  EXCI03GP.
           05  EXCI-REC-TYPE        PIC X(2).
           05  EXCI-EXCLUSION-NO          PIC X(12).
           05  EXCI-INLAND-REF            PIC X(10).
           05  EXCI-PORT-OF-LOADING       PIC X(5).
           05  EXCI-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  EXCI-PRIORITY              PIC S9(9) COMP.
           05  EXCI-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  EXCI-APPROVED-FLAG         PIC X.
           05  EXCI-LIEN-FLAG             PIC X.
           05  EXCI-QUANTITY              PIC S9(9) COMP.
           05  EXCI-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  EXCI-CURRENCY-CODE         PIC X(3).
           05  EXCI-REMARKS               PIC X(120).
           05  EXCI-FILLER          PIC X(17).
