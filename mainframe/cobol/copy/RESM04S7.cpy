      * ==================================================================
      * COPYBOOK : RESM04S7 - LEVANT MARINE RESERVE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RESM04S7.
           05  RESM-REC-TYPE        PIC X(2).
           05  RESM-RESERVE-NO            PIC X(12).
           05  RESM-MARINE-REF            PIC X(10).
           05  RESM-CANCELLED-FLAG        PIC X.
           05  RESM-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  RESM-VOYAGE-REF            PIC X(16).
           05  RESM-COUNTRY-CODE          PIC X(2).
           05  RESM-PORT-OF-DISCHARGE     PIC X(5).
           05  RESM-CURRENCY-CODE         PIC X(3).
           05  RESM-PORT-OF-LOADING       PIC X(5).
           05  RESM-FILLER          PIC X(23).
