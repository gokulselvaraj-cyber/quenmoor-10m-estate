      * ==================================================================
      * COPYBOOK : CONL05EA - EMEA1LIABILITY CONTAINER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CONL05EA.
           05  CONL-REC-TYPE        PIC X(2).
           05  CONL-CONTAINER-NO          PIC X(12).
           05  CONL-LIABILITY-REF         PIC X(12).
           05  CONL-CREATED-TS            PIC X(26).
           05  CONL-LIEN-FLAG             PIC X.
           05  CONL-PRIORITY              PIC S9(9) COMP.
           05  CONL-STATUS-CODE           PIC X(3).
           05  CONL-CARGO-CLASS           PIC X(4).
           05  CONL-BROKER-REF            PIC X(14).
           05  CONL-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  CONL-COUNTRY-CODE          PIC X(2).
           05  CONL-REMARKS               PIC X(120).
           05  CONL-QUANTITY              PIC S9(9) COMP.
           05  CONL-FILLER          PIC X(26).
