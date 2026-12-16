      * ==================================================================
      * COPYBOOK : CONI042C - BALTIC INLAND CONDITION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CONI042C.
           05  CONI-REC-TYPE        PIC X(2).
           05  CONI-CONDITION-NO          PIC X(12).
           05  CONI-INLAND-REF            PIC X(16).
           05  CONI-CONTAINER-COUNT       PIC S9(9) COMP.
           05  CONI-CARGO-CLASS           PIC X(4).
           05  CONI-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  CONI-QUANTITY              PIC S9(9) COMP.
           05  CONI-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  CONI-APPROVED-FLAG         PIC X.
           05  CONI-LIEN-FLAG             PIC X.
           05  CONI-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CONI-FILLER          PIC X(28).
