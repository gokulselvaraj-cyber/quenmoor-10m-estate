      * ==================================================================
      * COPYBOOK : EXCI07WP - GULF1INLAND EXCLUSION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  EXCI07WP.
           05  EXCI-REC-TYPE        PIC X(2).
           05  EXCI-EXCLUSION-NO          PIC X(12).
           05  EXCI-INLAND-REF            PIC X(16).
           05  EXCI-CARGO-CLASS           PIC X(4).
           05  EXCI-STATUS-CODE           PIC X(3).
           05  EXCI-VOYAGE-REF            PIC X(16).
           05  EXCI-PORT-OF-DISCHARGE     PIC X(5).
           05  EXCI-VESSEL-NAME           PIC X(40).
           05  EXCI-APPROVED-FLAG         PIC X.
           05  EXCI-SETTLEMENT-DATE       PIC 9(8).
           05  EXCI-SETTLEMENT-DATE-R REDEFINES EXCI-SETTLEMENT-DATE.
               10  EXCI-YYYY  PIC 9(4).
               10  EXCI-MM    PIC 99.
               10  EXCI-DD    PIC 99.
           05  EXCI-CREATED-BY            PIC X(12).
           05  EXCI-FILLER          PIC X(17).
