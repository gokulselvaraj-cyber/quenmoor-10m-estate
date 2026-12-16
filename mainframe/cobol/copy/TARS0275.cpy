      * ==================================================================
      * COPYBOOK : TARS0275 - AMER STORAGE TARIFF RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  TARS0275.
           05  TARS-REC-TYPE        PIC X(2).
           05  TARS-TARIFF-NO             PIC X(12).
           05  TARS-STORAGE-REF           PIC X(16).
           05  TARS-VOYAGE-REF            PIC X(16).
           05  TARS-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  TARS-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  TARS-SURVEYOR-REF          PIC X(12).
           05  TARS-CREATED-TS            PIC X(26).
           05  TARS-APPROVED-FLAG         PIC X.
           05  TARS-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  TARS-FILLER          PIC X(33).
