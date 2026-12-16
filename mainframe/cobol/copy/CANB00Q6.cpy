      * ==================================================================
      * COPYBOOK : CANB00Q6 - EMEA BROKER CANCELLATION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CANB00Q6.
           05  CANB-REC-TYPE        PIC X(2).
           05  CANB-CANCELLATION-NO       PIC X(12).
           05  CANB-BROKER-REF            PIC X(16).
           05  CANB-PORT-OF-LOADING       PIC X(5).
           05  CANB-REMARKS               PIC X(120).
           05  CANB-LINE-COUNT            PIC S9(9) COMP.
           05  CANB-SETTLEMENT-DATE       PIC 9(8).
           05  CANB-SETTLEMENT-DATE-R REDEFINES CANB-SETTLEMENT-DATE.
               10  CANB-YYYY  PIC 9(4).
               10  CANB-MM    PIC 99.
               10  CANB-DD    PIC 99.
           05  CANB-CURRENCY-CODE         PIC X(3).
           05  CANB-COUNTRY-CODE          PIC X(2).
           05  CANB-APPROVED-FLAG         PIC X.
           05  CANB-PORT-OF-DISCHARGE     PIC X(5).
           05  CANB-TREATY-REF            PIC X(12).
           05  CANB-FILLER          PIC X(22).
