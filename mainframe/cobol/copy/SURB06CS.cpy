      * ==================================================================
      * COPYBOOK : SURB06CS - AMER1BROKER SURVEYOR RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SURB06CS.
           05  SURB-REC-TYPE        PIC X(2).
           05  SURB-SURVEYOR-NO           PIC X(12).
           05  SURB-BROKER-REF            PIC X(10).
           05  SURB-CREATED-BY            PIC X(12).
           05  SURB-CARGO-CLASS           PIC X(4).
           05  SURB-LINE-COUNT            PIC S9(9) COMP.
           05  SURB-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  SURB-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  SURB-UPDATED-TS            PIC X(26).
           05  SURB-CONTAINER-COUNT       PIC S9(9) COMP.
           05  SURB-LIEN-FLAG             PIC X.
           05  SURB-APPROVED-FLAG         PIC X.
           05  SURB-PORT-OF-LOADING       PIC X(5).
           05  SURB-FILLER          PIC X(20).
