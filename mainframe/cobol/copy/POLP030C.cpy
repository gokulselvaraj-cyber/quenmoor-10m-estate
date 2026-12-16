      * ==================================================================
      * COPYBOOK : POLP030C - IBERIA PROJECT POLICY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  POLP030C.
           05  POLP-REC-TYPE        PIC X(2).
           05  POLP-POLICY-NO             PIC X(12).
           05  POLP-PROJECT-REF           PIC X(16).
           05  POLP-APPROVED-FLAG         PIC X.
           05  POLP-UPDATED-TS            PIC X(26).
           05  POLP-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  POLP-STATUS-CODE           PIC X(3).
           05  POLP-INSURED-NAME          PIC X(60).
           05  POLP-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  POLP-QUANTITY              PIC S9(9) COMP.
           05  POLP-CONTAINER-COUNT       PIC S9(9) COMP.
           05  POLP-FILLER          PIC X(28).
