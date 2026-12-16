      * ==================================================================
      * COPYBOOK : VOYL05AC - EMEA1LIABILITY VOYAGE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  VOYL05AC.
           05  VOYL-REC-TYPE        PIC X(2).
           05  VOYL-VOYAGE-NO             PIC X(12).
           05  VOYL-LIABILITY-REF         PIC X(12).
           05  VOYL-UPDATED-TS            PIC X(26).
           05  VOYL-CONTAINER-COUNT       PIC S9(9) COMP.
           05  VOYL-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  VOYL-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  VOYL-QUANTITY              PIC S9(9) COMP.
           05  VOYL-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  VOYL-PRIORITY              PIC S9(9) COMP.
           05  VOYL-FILLER          PIC X(28).
