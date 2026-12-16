      * ==================================================================
      * COPYBOOK : EXCI068P - AMER1INLAND EXCLUSION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  EXCI068P.
           05  EXCI-REC-TYPE        PIC X(2).
           05  EXCI-EXCLUSION-NO          PIC X(12).
           05  EXCI-INLAND-REF            PIC X(16).
           05  EXCI-STATUS-CODE           PIC X(3).
           05  EXCI-PRIORITY              PIC S9(9) COMP.
           05  EXCI-CREATED-BY            PIC X(12).
           05  EXCI-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  EXCI-PERIL-CODE            PIC X(4).
           05  EXCI-CONTAINER-COUNT       PIC S9(9) COMP.
           05  EXCI-CREATED-TS            PIC X(26).
           05  EXCI-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  EXCI-FILLER          PIC X(17).
