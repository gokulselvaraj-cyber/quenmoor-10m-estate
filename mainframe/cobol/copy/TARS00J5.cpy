      * ==================================================================
      * COPYBOOK : TARS00J5 - STORAGE TARIFF RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  TARS00J5.
           05  TARS-REC-TYPE        PIC X(2).
           05  TARS-TARIFF-NO             PIC X(12).
           05  TARS-STORAGE-REF           PIC X(16).
           05  TARS-VOYAGE-REF            PIC X(16).
           05  TARS-REMARKS               PIC X(120).
           05  TARS-PORT-OF-DISCHARGE     PIC X(5).
           05  TARS-SURVEYOR-REF          PIC X(12).
           05  TARS-APPROVED-FLAG         PIC X.
           05  TARS-LIEN-FLAG             PIC X.
           05  TARS-PORT-OF-LOADING       PIC X(5).
           05  TARS-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  TARS-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  TARS-CARGO-CLASS           PIC X(4).
           05  TARS-FILLER          PIC X(33).
