      * ==================================================================
      * COPYBOOK : EXCI065F - AMER1INLAND EXCESS RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  EXCI065F.
           05  EXCI-REC-TYPE        PIC X(2).
           05  EXCI-EXCESS-NO             PIC X(12).
           05  EXCI-INLAND-REF            PIC X(16).
           05  EXCI-STATUS-CODE           PIC X(3).
           05  EXCI-QUANTITY              PIC S9(9) COMP.
           05  EXCI-INSURED-NAME          PIC X(60).
           05  EXCI-APPROVED-FLAG         PIC X.
           05  EXCI-CARGO-CLASS           PIC X(4).
           05  EXCI-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  EXCI-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  EXCI-CREATED-BY            PIC X(12).
           05  EXCI-FILLER          PIC X(19).
