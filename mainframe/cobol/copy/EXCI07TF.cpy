      * ==================================================================
      * COPYBOOK : EXCI07TF - GULF1INLAND EXCESS RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  EXCI07TF.
           05  EXCI-REC-TYPE        PIC X(2).
           05  EXCI-EXCESS-NO             PIC X(12).
           05  EXCI-INLAND-REF            PIC X(16).
           05  EXCI-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  EXCI-VOYAGE-REF            PIC X(16).
           05  EXCI-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  EXCI-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  EXCI-EXPIRY-DATE           PIC 9(8).
           05  EXCI-EXPIRY-DATE-R REDEFINES EXCI-EXPIRY-DATE.
               10  EXCI-YYYY  PIC 9(4).
               10  EXCI-MM    PIC 99.
               10  EXCI-DD    PIC 99.
           05  EXCI-UPDATED-TS            PIC X(26).
           05  EXCI-PORT-OF-DISCHARGE     PIC X(5).
           05  EXCI-CONTAINER-COUNT       PIC S9(9) COMP.
           05  EXCI-FILLER          PIC X(19).
