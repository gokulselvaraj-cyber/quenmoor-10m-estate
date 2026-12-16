      * ==================================================================
      * COPYBOOK : LIMH04FQ - BALTIC HULL LIMIT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  LIMH04FQ.
           05  LIMH-REC-TYPE        PIC X(2).
           05  LIMH-LIMIT-NO              PIC X(12).
           05  LIMH-HULL-REF              PIC X(12).
           05  LIMH-CARGO-CLASS           PIC X(4).
           05  LIMH-PORT-OF-LOADING       PIC X(5).
           05  LIMH-CANCELLED-FLAG        PIC X.
           05  LIMH-INSURED-NAME          PIC X(60).
           05  LIMH-CONTAINER-COUNT       PIC S9(9) COMP.
           05  LIMH-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  LIMH-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  LIMH-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  LIMH-QUANTITY              PIC S9(9) COMP.
           05  LIMH-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  LIMH-CREATED-BY            PIC X(12).
           05  LIMH-LIEN-FLAG             PIC X.
           05  LIMH-FILLER          PIC X(30).
