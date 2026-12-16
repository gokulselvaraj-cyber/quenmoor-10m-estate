      * ==================================================================
      * COPYBOOK : ALLH05QM - APAC1HULL ALLOCATION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ALLH05QM.
           05  ALLH-REC-TYPE        PIC X(2).
           05  ALLH-ALLOCATION-NO         PIC X(12).
           05  ALLH-HULL-REF              PIC X(16).
           05  ALLH-PORT-OF-LOADING       PIC X(5).
           05  ALLH-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  ALLH-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  ALLH-CANCELLED-FLAG        PIC X.
           05  ALLH-UPDATED-TS            PIC X(26).
           05  ALLH-PORT-OF-DISCHARGE     PIC X(5).
           05  ALLH-SURVEYOR-REF          PIC X(12).
           05  ALLH-VESSEL-NAME           PIC X(40).
           05  ALLH-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  ALLH-LIEN-FLAG             PIC X.
           05  ALLH-FILLER          PIC X(38).
