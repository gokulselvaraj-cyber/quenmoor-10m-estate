      * ==================================================================
      * COPYBOOK : EXCC03BP - IBERIA CARGO EXCLUSION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  EXCC03BP.
           05  EXCC-REC-TYPE        PIC X(2).
           05  EXCC-EXCLUSION-NO          PIC X(12).
           05  EXCC-CARGO-REF             PIC X(10).
           05  EXCC-CONTAINER-COUNT       PIC S9(9) COMP.
           05  EXCC-CARGO-CLASS           PIC X(4).
           05  EXCC-PERIL-CODE            PIC X(4).
           05  EXCC-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  EXCC-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  EXCC-QUANTITY              PIC S9(9) COMP.
           05  EXCC-LIEN-FLAG             PIC X.
           05  EXCC-PORT-OF-DISCHARGE     PIC X(5).
           05  EXCC-VESSEL-NAME           PIC X(40).
           05  EXCC-CREATED-TS            PIC X(26).
           05  EXCC-FILLER          PIC X(29).
