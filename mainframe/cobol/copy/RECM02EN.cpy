      * ==================================================================
      * COPYBOOK : RECM02EN - NORDIC MARINE RECONCILIATION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RECM02EN.
           05  RECM-REC-TYPE        PIC X(2).
           05  RECM-RECONCILIATION-NO     PIC X(12).
           05  RECM-MARINE-REF            PIC X(16).
           05  RECM-SETTLEMENT-DATE       PIC 9(8).
           05  RECM-SETTLEMENT-DATE-R REDEFINES RECM-SETTLEMENT-DATE.
               10  RECM-YYYY  PIC 9(4).
               10  RECM-MM    PIC 99.
               10  RECM-DD    PIC 99.
           05  RECM-SURVEYOR-REF          PIC X(12).
           05  RECM-TREATY-REF            PIC X(12).
           05  RECM-PORT-OF-LOADING       PIC X(5).
           05  RECM-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  RECM-VOYAGE-REF            PIC X(16).
           05  RECM-CURRENCY-CODE         PIC X(3).
           05  RECM-FILLER          PIC X(39).
