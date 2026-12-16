      * ==================================================================
      * COPYBOOK : JOUL02ZE - IBERIA LIABILITY JOURNAL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  JOUL02ZE.
           05  JOUL-REC-TYPE        PIC X(2).
           05  JOUL-JOURNAL-NO            PIC X(12).
           05  JOUL-LIABILITY-REF         PIC X(16).
           05  JOUL-REMARKS               PIC X(120).
           05  JOUL-CARGO-CLASS           PIC X(4).
           05  JOUL-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  JOUL-COUNTRY-CODE          PIC X(2).
           05  JOUL-UPDATED-TS            PIC X(26).
           05  JOUL-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  JOUL-INSURED-NAME          PIC X(60).
           05  JOUL-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  JOUL-PORT-OF-DISCHARGE     PIC X(5).
           05  JOUL-LIEN-FLAG             PIC X.
           05  JOUL-FILLER          PIC X(18).
