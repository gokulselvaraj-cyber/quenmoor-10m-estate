      * ==================================================================
      * COPYBOOK : LIMM029E - NORDIC MARINE LIMIT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  LIMM029E.
           05  LIMM-REC-TYPE        PIC X(2).
           05  LIMM-LIMIT-NO              PIC X(12).
           05  LIMM-MARINE-REF            PIC X(12).
           05  LIMM-VESSEL-NAME           PIC X(40).
           05  LIMM-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  LIMM-CONTAINER-COUNT       PIC S9(9) COMP.
           05  LIMM-LINE-COUNT            PIC S9(9) COMP.
           05  LIMM-CURRENCY-CODE         PIC X(3).
           05  LIMM-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  LIMM-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  LIMM-EXPIRY-DATE           PIC 9(8).
           05  LIMM-EXPIRY-DATE-R REDEFINES LIMM-EXPIRY-DATE.
               10  LIMM-YYYY  PIC 9(4).
               10  LIMM-MM    PIC 99.
               10  LIMM-DD    PIC 99.
           05  LIMM-PORT-OF-DISCHARGE     PIC X(5).
           05  LIMM-FILLER          PIC X(18).
