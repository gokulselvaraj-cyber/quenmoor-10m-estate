      * ==================================================================
      * COPYBOOK : EXCI06SP - NORDIC1INLAND EXCLUSION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  EXCI06SP.
           05  EXCI-REC-TYPE        PIC X(2).
           05  EXCI-EXCLUSION-NO          PIC X(12).
           05  EXCI-INLAND-REF            PIC X(10).
           05  EXCI-EXPIRY-DATE           PIC 9(8).
           05  EXCI-EXPIRY-DATE-R REDEFINES EXCI-EXPIRY-DATE.
               10  EXCI-YYYY  PIC 9(4).
               10  EXCI-MM    PIC 99.
               10  EXCI-DD    PIC 99.
           05  EXCI-CARGO-CLASS           PIC X(4).
           05  EXCI-REMARKS               PIC X(120).
           05  EXCI-PRIORITY              PIC S9(9) COMP.
           05  EXCI-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  EXCI-STATUS-CODE           PIC X(3).
           05  EXCI-PORT-OF-DISCHARGE     PIC X(5).
           05  EXCI-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  EXCI-FILLER          PIC X(17).
