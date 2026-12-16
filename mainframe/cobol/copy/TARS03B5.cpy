      * ==================================================================
      * COPYBOOK : TARS03B5 - IBERIA STORAGE TARIFF RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  TARS03B5.
           05  TARS-REC-TYPE        PIC X(2).
           05  TARS-TARIFF-NO             PIC X(12).
           05  TARS-STORAGE-REF           PIC X(16).
           05  TARS-PORT-OF-LOADING       PIC X(5).
           05  TARS-STATUS-CODE           PIC X(3).
           05  TARS-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  TARS-VOYAGE-REF            PIC X(16).
           05  TARS-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  TARS-CREATED-BY            PIC X(12).
           05  TARS-QUANTITY              PIC S9(9) COMP.
           05  TARS-FILLER          PIC X(33).
