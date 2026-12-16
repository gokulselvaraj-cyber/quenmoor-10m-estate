      * ==================================================================
      * COPYBOOK : EXPI00V9 - EMEA INLAND EXPOSURE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  EXPI00V9.
           05  EXPI-REC-TYPE        PIC X(2).
           05  EXPI-EXPOSURE-NO           PIC X(12).
           05  EXPI-INLAND-REF            PIC X(12).
           05  EXPI-LIEN-FLAG             PIC X.
           05  EXPI-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  EXPI-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  EXPI-CONTAINER-COUNT       PIC S9(9) COMP.
           05  EXPI-STATUS-CODE           PIC X(3).
           05  EXPI-CARGO-CLASS           PIC X(4).
           05  EXPI-CREATED-BY            PIC X(12).
           05  EXPI-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  EXPI-QUANTITY              PIC S9(9) COMP.
           05  EXPI-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  EXPI-FILLER          PIC X(37).
