      * ==================================================================
      * COPYBOOK : EXCS03ID - GULF STORAGE EXCLUSION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  EXCS03ID.
           05  EXCS-REC-TYPE        PIC X(2).
           05  EXCS-EXCLUSION-NO          PIC X(12).
           05  EXCS-STORAGE-REF           PIC X(10).
           05  EXCS-VESSEL-NAME           PIC X(40).
           05  EXCS-PORT-OF-DISCHARGE     PIC X(5).
           05  EXCS-VOYAGE-REF            PIC X(16).
           05  EXCS-CARGO-CLASS           PIC X(4).
           05  EXCS-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  EXCS-QUANTITY              PIC S9(9) COMP.
           05  EXCS-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  EXCS-PORT-OF-LOADING       PIC X(5).
           05  EXCS-CREATED-BY            PIC X(12).
           05  EXCS-COUNTRY-CODE          PIC X(2).
           05  EXCS-FILLER          PIC X(29).
