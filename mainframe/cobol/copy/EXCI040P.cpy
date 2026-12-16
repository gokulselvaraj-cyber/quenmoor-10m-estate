      * ==================================================================
      * COPYBOOK : EXCI040P - BALTIC INLAND EXCLUSION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  EXCI040P.
           05  EXCI-REC-TYPE        PIC X(2).
           05  EXCI-EXCLUSION-NO          PIC X(12).
           05  EXCI-INLAND-REF            PIC X(12).
           05  EXCI-VOYAGE-REF            PIC X(16).
           05  EXCI-EFFECTIVE-DATE        PIC 9(8).
           05  EXCI-EFFECTIVE-DATE-R REDEFINES EXCI-EFFECTIVE-DATE.
               10  EXCI-YYYY  PIC 9(4).
               10  EXCI-MM    PIC 99.
               10  EXCI-DD    PIC 99.
           05  EXCI-SETTLEMENT-DATE       PIC 9(8).
           05  EXCI-SETTLEMENT-DATE-R REDEFINES EXCI-SETTLEMENT-DATE.
               10  EXCI-YYYY  PIC 9(4).
               10  EXCI-MM    PIC 99.
               10  EXCI-DD    PIC 99.
           05  EXCI-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  EXCI-BROKER-REF            PIC X(14).
           05  EXCI-PERIL-CODE            PIC X(4).
           05  EXCI-CREATED-BY            PIC X(12).
           05  EXCI-FILLER          PIC X(17).
