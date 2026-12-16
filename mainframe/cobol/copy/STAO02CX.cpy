      * ==================================================================
      * COPYBOOK : STAO02CX - NORDIC OFFSHORE STATEMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  STAO02CX.
           05  STAO-REC-TYPE        PIC X(2).
           05  STAO-STATEMENT-NO          PIC X(12).
           05  STAO-OFFSHORE-REF          PIC X(12).
           05  STAO-VESSEL-NAME           PIC X(40).
           05  STAO-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  STAO-TREATY-REF            PIC X(12).
           05  STAO-LIEN-FLAG             PIC X.
           05  STAO-UPDATED-TS            PIC X(26).
           05  STAO-QUANTITY              PIC S9(9) COMP.
           05  STAO-CREATED-BY            PIC X(12).
           05  STAO-PORT-OF-DISCHARGE     PIC X(5).
           05  STAO-BROKER-REF            PIC X(14).
           05  STAO-FILLER          PIC X(25).
