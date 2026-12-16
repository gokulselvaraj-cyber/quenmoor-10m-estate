      * ==================================================================
      * COPYBOOK : CESI05EV - EMEA1INLAND CESSION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CESI05EV.
           05  CESI-REC-TYPE        PIC X(2).
           05  CESI-CESSION-NO            PIC X(12).
           05  CESI-INLAND-REF            PIC X(12).
           05  CESI-CARGO-CLASS           PIC X(4).
           05  CESI-PORT-OF-LOADING       PIC X(5).
           05  CESI-QUANTITY              PIC S9(9) COMP.
           05  CESI-LINE-COUNT            PIC S9(9) COMP.
           05  CESI-LIEN-FLAG             PIC X.
           05  CESI-APPROVED-FLAG         PIC X.
           05  CESI-COUNTRY-CODE          PIC X(2).
           05  CESI-CREATED-TS            PIC X(26).
           05  CESI-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  CESI-FILLER          PIC X(23).
