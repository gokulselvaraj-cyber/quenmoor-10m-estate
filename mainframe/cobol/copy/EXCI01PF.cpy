      * ==================================================================
      * COPYBOOK : EXCI01PF - AMER INLAND EXCESS RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  EXCI01PF.
           05  EXCI-REC-TYPE        PIC X(2).
           05  EXCI-EXCESS-NO             PIC X(12).
           05  EXCI-INLAND-REF            PIC X(16).
           05  EXCI-CONTAINER-COUNT       PIC S9(9) COMP.
           05  EXCI-VESSEL-NAME           PIC X(40).
           05  EXCI-LIEN-FLAG             PIC X.
           05  EXCI-PERIL-CODE            PIC X(4).
           05  EXCI-STATUS-CODE           PIC X(3).
           05  EXCI-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  EXCI-INSURED-NAME          PIC X(60).
           05  EXCI-UPDATED-TS            PIC X(26).
           05  EXCI-CREATED-BY            PIC X(12).
           05  EXCI-FILLER          PIC X(19).
