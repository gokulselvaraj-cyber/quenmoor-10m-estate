      * ==================================================================
      * COPYBOOK : RESM07K7 - IBERIA1MARINE RESERVE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RESM07K7.
           05  RESM-REC-TYPE        PIC X(2).
           05  RESM-RESERVE-NO            PIC X(12).
           05  RESM-MARINE-REF            PIC X(10).
           05  RESM-CREATED-TS            PIC X(26).
           05  RESM-COUNTRY-CODE          PIC X(2).
           05  RESM-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  RESM-PRIORITY              PIC S9(9) COMP.
           05  RESM-CANCELLED-FLAG        PIC X.
           05  RESM-LIEN-FLAG             PIC X.
           05  RESM-PORT-OF-LOADING       PIC X(5).
           05  RESM-FILLER          PIC X(23).
