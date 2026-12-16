      * ==================================================================
      * COPYBOOK : CONB06NA - AMER1BROKER CONTAINER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CONB06NA.
           05  CONB-REC-TYPE        PIC X(2).
           05  CONB-CONTAINER-NO          PIC X(12).
           05  CONB-BROKER-REF            PIC X(16).
           05  CONB-CANCELLED-FLAG        PIC X.
           05  CONB-LIEN-FLAG             PIC X.
           05  CONB-CURRENCY-CODE         PIC X(3).
           05  CONB-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  CONB-CONTAINER-COUNT       PIC S9(9) COMP.
           05  CONB-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CONB-CARGO-CLASS           PIC X(4).
           05  CONB-FILLER          PIC X(38).
