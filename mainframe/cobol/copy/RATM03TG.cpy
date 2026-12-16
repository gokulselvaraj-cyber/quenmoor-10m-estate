      * ==================================================================
      * COPYBOOK : RATM03TG - GULF MARINE RATE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RATM03TG.
           05  RATM-REC-TYPE        PIC X(2).
           05  RATM-RATE-NO               PIC X(12).
           05  RATM-MARINE-REF            PIC X(12).
           05  RATM-TREATY-REF            PIC X(12).
           05  RATM-LINE-COUNT            PIC S9(9) COMP.
           05  RATM-INSURED-NAME          PIC X(60).
           05  RATM-SETTLEMENT-DATE       PIC 9(8).
           05  RATM-SETTLEMENT-DATE-R REDEFINES RATM-SETTLEMENT-DATE.
               10  RATM-YYYY  PIC 9(4).
               10  RATM-MM    PIC 99.
               10  RATM-DD    PIC 99.
           05  RATM-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  RATM-COUNTRY-CODE          PIC X(2).
           05  RATM-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  RATM-STATUS-CODE           PIC X(3).
           05  RATM-CREATED-BY            PIC X(12).
           05  RATM-FILLER          PIC X(20).
