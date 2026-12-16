      * ==================================================================
      * COPYBOOK : LIMM03DE - GULF MARINE LIMIT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  LIMM03DE.
           05  LIMM-REC-TYPE        PIC X(2).
           05  LIMM-LIMIT-NO              PIC X(12).
           05  LIMM-MARINE-REF            PIC X(16).
           05  LIMM-LINE-COUNT            PIC S9(9) COMP.
           05  LIMM-PORT-OF-LOADING       PIC X(5).
           05  LIMM-CURRENCY-CODE         PIC X(3).
           05  LIMM-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  LIMM-PERIL-CODE            PIC X(4).
           05  LIMM-BROKER-REF            PIC X(14).
           05  LIMM-COUNTRY-CODE          PIC X(2).
           05  LIMM-FILLER          PIC X(18).
