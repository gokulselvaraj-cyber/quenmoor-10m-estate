      * ==================================================================
      * COPYBOOK : ENDF02GH - NORDIC FLEET ENDORSEMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ENDF02GH.
           05  ENDF-REC-TYPE        PIC X(2).
           05  ENDF-ENDORSEMENT-NO        PIC X(12).
           05  ENDF-FLEET-REF             PIC X(12).
           05  ENDF-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  ENDF-PORT-OF-DISCHARGE     PIC X(5).
           05  ENDF-UPDATED-TS            PIC X(26).
           05  ENDF-COUNTRY-CODE          PIC X(2).
           05  ENDF-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  ENDF-BROKER-REF            PIC X(14).
           05  ENDF-PORT-OF-LOADING       PIC X(5).
           05  ENDF-CANCELLED-FLAG        PIC X.
           05  ENDF-FILLER          PIC X(33).
