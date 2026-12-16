      * ==================================================================
      * COPYBOOK : EXCB05VF - APAC1BROKER EXCESS RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  EXCB05VF.
           05  EXCB-REC-TYPE        PIC X(2).
           05  EXCB-EXCESS-NO             PIC X(12).
           05  EXCB-BROKER-REF            PIC X(12).
           05  EXCB-PORT-OF-DISCHARGE     PIC X(5).
           05  EXCB-CONTAINER-COUNT       PIC S9(9) COMP.
           05  EXCB-CANCELLED-FLAG        PIC X.
           05  EXCB-CREATED-BY            PIC X(12).
           05  EXCB-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  EXCB-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  EXCB-LIEN-FLAG             PIC X.
           05  EXCB-FILLER          PIC X(19).
