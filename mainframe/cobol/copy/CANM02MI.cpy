      * ==================================================================
      * COPYBOOK : CANM02MI - NORDIC MARINE CANCELLATION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CANM02MI.
           05  CANM-REC-TYPE        PIC X(2).
           05  CANM-CANCELLATION-NO       PIC X(12).
           05  CANM-MARINE-REF            PIC X(10).
           05  CANM-SETTLEMENT-DATE       PIC 9(8).
           05  CANM-SETTLEMENT-DATE-R REDEFINES CANM-SETTLEMENT-DATE.
               10  CANM-YYYY  PIC 9(4).
               10  CANM-MM    PIC 99.
               10  CANM-DD    PIC 99.
           05  CANM-PORT-OF-LOADING       PIC X(5).
           05  CANM-TREATY-REF            PIC X(12).
           05  CANM-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  CANM-EXPIRY-DATE           PIC 9(8).
           05  CANM-EXPIRY-DATE-R REDEFINES CANM-EXPIRY-DATE.
               10  CANM-YYYY  PIC 9(4).
               10  CANM-MM    PIC 99.
               10  CANM-DD    PIC 99.
           05  CANM-LINE-COUNT            PIC S9(9) COMP.
           05  CANM-CREATED-BY            PIC X(12).
           05  CANM-STATUS-CODE           PIC X(3).
           05  CANM-PERIL-CODE            PIC X(4).
           05  CANM-CONTAINER-COUNT       PIC S9(9) COMP.
           05  CANM-FILLER          PIC X(34).
