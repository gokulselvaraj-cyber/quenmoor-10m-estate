      * ==================================================================
      * COPYBOOK : STAO06SX - NORDIC1OFFSHORE STATEMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  STAO06SX.
           05  STAO-REC-TYPE        PIC X(2).
           05  STAO-STATEMENT-NO          PIC X(12).
           05  STAO-OFFSHORE-REF          PIC X(12).
           05  STAO-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  STAO-CANCELLED-FLAG        PIC X.
           05  STAO-CREATED-BY            PIC X(12).
           05  STAO-INSURED-NAME          PIC X(60).
           05  STAO-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  STAO-QUANTITY              PIC S9(9) COMP.
           05  STAO-TREATY-REF            PIC X(12).
           05  STAO-REMARKS               PIC X(120).
           05  STAO-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  STAO-VOYAGE-REF            PIC X(16).
           05  STAO-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  STAO-LINE-COUNT            PIC S9(9) COMP.
           05  STAO-FILLER          PIC X(25).
