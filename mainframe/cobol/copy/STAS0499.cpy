      * ==================================================================
      * COPYBOOK : STAS0499 - BALTIC STORAGE STATEMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  STAS0499.
           05  STAS-REC-TYPE        PIC X(2).
           05  STAS-STATEMENT-NO          PIC X(12).
           05  STAS-STORAGE-REF           PIC X(10).
           05  STAS-PORT-OF-DISCHARGE     PIC X(5).
           05  STAS-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  STAS-LIEN-FLAG             PIC X.
           05  STAS-QUANTITY              PIC S9(9) COMP.
           05  STAS-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  STAS-VOYAGE-REF            PIC X(16).
           05  STAS-COUNTRY-CODE          PIC X(2).
           05  STAS-CARGO-CLASS           PIC X(4).
           05  STAS-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  STAS-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  STAS-TREATY-REF            PIC X(12).
           05  STAS-FILLER          PIC X(37).
