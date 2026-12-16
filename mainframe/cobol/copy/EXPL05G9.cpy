      * ==================================================================
      * COPYBOOK : EXPL05G9 - EMEA1LIABILITY EXPOSURE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  EXPL05G9.
           05  EXPL-REC-TYPE        PIC X(2).
           05  EXPL-EXPOSURE-NO           PIC X(12).
           05  EXPL-LIABILITY-REF         PIC X(12).
           05  EXPL-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  EXPL-CONTAINER-COUNT       PIC S9(9) COMP.
           05  EXPL-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  EXPL-BROKER-REF            PIC X(14).
           05  EXPL-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  EXPL-QUANTITY              PIC S9(9) COMP.
           05  EXPL-LIEN-FLAG             PIC X.
           05  EXPL-FILLER          PIC X(25).
