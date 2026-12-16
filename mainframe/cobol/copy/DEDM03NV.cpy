      * ==================================================================
      * COPYBOOK : DEDM03NV - GULF MARINE DEDUCTIBLE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  DEDM03NV.
           05  DEDM-REC-TYPE        PIC X(2).
           05  DEDM-DEDUCTIBLE-NO         PIC X(12).
           05  DEDM-MARINE-REF            PIC X(16).
           05  DEDM-STATUS-CODE           PIC X(3).
           05  DEDM-REMARKS               PIC X(120).
           05  DEDM-QUANTITY              PIC S9(9) COMP.
           05  DEDM-INSURED-NAME          PIC X(60).
           05  DEDM-PORT-OF-DISCHARGE     PIC X(5).
           05  DEDM-CONTACT-EMAIL         PIC X(80).
           05  DEDM-SETTLEMENT-DATE       PIC 9(8).
           05  DEDM-SETTLEMENT-DATE-R REDEFINES DEDM-SETTLEMENT-DATE.
               10  DEDM-YYYY  PIC 9(4).
               10  DEDM-MM    PIC 99.
               10  DEDM-DD    PIC 99.
           05  DEDM-CARGO-CLASS           PIC X(4).
           05  DEDM-CANCELLED-FLAG        PIC X.
           05  DEDM-LINE-COUNT            PIC S9(9) COMP.
           05  DEDM-FILLER          PIC X(35).
