      * ==================================================================
      * COPYBOOK : EXCI015F - APAC INLAND EXCESS RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  EXCI015F.
           05  EXCI-REC-TYPE        PIC X(2).
           05  EXCI-EXCESS-NO             PIC X(12).
           05  EXCI-INLAND-REF            PIC X(10).
           05  EXCI-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  EXCI-REMARKS               PIC X(120).
           05  EXCI-PRIORITY              PIC S9(9) COMP.
           05  EXCI-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  EXCI-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  EXCI-INSURED-NAME          PIC X(60).
           05  EXCI-LINE-COUNT            PIC S9(9) COMP.
           05  EXCI-CREATED-BY            PIC X(12).
           05  EXCI-CANCELLED-FLAG        PIC X.
           05  EXCI-FILLER          PIC X(19).
