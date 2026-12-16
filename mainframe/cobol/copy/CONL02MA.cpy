      * ==================================================================
      * COPYBOOK : CONL02MA - NORDIC LIABILITY CONTAINER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CONL02MA.
           05  CONL-REC-TYPE        PIC X(2).
           05  CONL-CONTAINER-NO          PIC X(12).
           05  CONL-LIABILITY-REF         PIC X(16).
           05  CONL-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  CONL-UPDATED-TS            PIC X(26).
           05  CONL-CANCELLED-FLAG        PIC X.
           05  CONL-VESSEL-NAME           PIC X(40).
           05  CONL-LIEN-FLAG             PIC X.
           05  CONL-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  CONL-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  CONL-FILLER          PIC X(26).
