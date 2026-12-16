      * ==================================================================
      * COPYBOOK : LIMM03XE - BALTIC MARINE LIMIT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  LIMM03XE.
           05  LIMM-REC-TYPE        PIC X(2).
           05  LIMM-LIMIT-NO              PIC X(12).
           05  LIMM-MARINE-REF            PIC X(16).
           05  LIMM-PORT-OF-DISCHARGE     PIC X(5).
           05  LIMM-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  LIMM-SETTLEMENT-DATE       PIC 9(8).
           05  LIMM-SETTLEMENT-DATE-R REDEFINES LIMM-SETTLEMENT-DATE.
               10  LIMM-YYYY  PIC 9(4).
               10  LIMM-MM    PIC 99.
               10  LIMM-DD    PIC 99.
           05  LIMM-CONTAINER-COUNT       PIC S9(9) COMP.
           05  LIMM-COUNTRY-CODE          PIC X(2).
           05  LIMM-CONTACT-EMAIL         PIC X(80).
           05  LIMM-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  LIMM-FILLER          PIC X(18).
