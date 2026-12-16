      * ==================================================================
      * COPYBOOK : DEPM0099 - MARINE DEPOT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  DEPM0099.
           05  DEPM-REC-TYPE        PIC X(2).
           05  DEPM-DEPOT-NO              PIC X(12).
           05  DEPM-MARINE-REF            PIC X(16).
           05  DEPM-CREATED-BY            PIC X(12).
           05  DEPM-BROKER-REF            PIC X(14).
           05  DEPM-CONTAINER-COUNT       PIC S9(9) COMP.
           05  DEPM-PORT-OF-LOADING       PIC X(5).
           05  DEPM-CONTACT-EMAIL         PIC X(80).
           05  DEPM-PRIORITY              PIC S9(9) COMP.
           05  DEPM-LINE-COUNT            PIC S9(9) COMP.
           05  DEPM-PORT-OF-DISCHARGE     PIC X(5).
           05  DEPM-SETTLEMENT-DATE       PIC 9(8).
           05  DEPM-SETTLEMENT-DATE-R REDEFINES DEPM-SETTLEMENT-DATE.
               10  DEPM-YYYY  PIC 9(4).
               10  DEPM-MM    PIC 99.
               10  DEPM-DD    PIC 99.
           05  DEPM-VESSEL-NAME           PIC X(40).
           05  DEPM-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  DEPM-UPDATED-TS            PIC X(26).
           05  DEPM-FILLER          PIC X(37).
