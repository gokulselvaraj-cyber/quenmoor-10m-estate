      * ==================================================================
      * COPYBOOK : RESM05C7 - EMEA1MARINE RESERVE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RESM05C7.
           05  RESM-REC-TYPE        PIC X(2).
           05  RESM-RESERVE-NO            PIC X(12).
           05  RESM-MARINE-REF            PIC X(16).
           05  RESM-PRIORITY              PIC S9(9) COMP.
           05  RESM-PORT-OF-LOADING       PIC X(5).
           05  RESM-QUANTITY              PIC S9(9) COMP.
           05  RESM-CURRENCY-CODE         PIC X(3).
           05  RESM-PERIL-CODE            PIC X(4).
           05  RESM-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  RESM-CREATED-BY            PIC X(12).
           05  RESM-FILLER          PIC X(23).
