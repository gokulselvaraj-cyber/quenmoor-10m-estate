      * ==================================================================
      * COPYBOOK : RESM03O7 - GULF MARINE RESERVE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RESM03O7.
           05  RESM-REC-TYPE        PIC X(2).
           05  RESM-RESERVE-NO            PIC X(12).
           05  RESM-MARINE-REF            PIC X(10).
           05  RESM-CREATED-BY            PIC X(12).
           05  RESM-LIEN-FLAG             PIC X.
           05  RESM-INSURED-NAME          PIC X(60).
           05  RESM-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  RESM-UPDATED-TS            PIC X(26).
           05  RESM-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  RESM-COUNTRY-CODE          PIC X(2).
           05  RESM-CURRENCY-CODE         PIC X(3).
           05  RESM-CANCELLED-FLAG        PIC X.
           05  RESM-REMARKS               PIC X(120).
           05  RESM-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  RESM-FILLER          PIC X(23).
