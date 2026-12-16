      * ==================================================================
      * COPYBOOK : PAYP02TS - IBERIA PROJECT PAYMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  PAYP02TS.
           05  PAYP-REC-TYPE        PIC X(2).
           05  PAYP-PAYMENT-NO            PIC X(12).
           05  PAYP-PROJECT-REF           PIC X(12).
           05  PAYP-STATUS-CODE           PIC X(3).
           05  PAYP-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  PAYP-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  PAYP-APPROVED-FLAG         PIC X.
           05  PAYP-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  PAYP-LIEN-FLAG             PIC X.
           05  PAYP-LINE-COUNT            PIC S9(9) COMP.
           05  PAYP-REMARKS               PIC X(120).
           05  PAYP-CARGO-CLASS           PIC X(4).
           05  PAYP-FILLER          PIC X(32).
