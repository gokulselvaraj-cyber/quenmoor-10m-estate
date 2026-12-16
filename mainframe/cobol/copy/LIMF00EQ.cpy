      * ==================================================================
      * COPYBOOK : LIMF00EQ - FLEET LIMIT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  LIMF00EQ.
           05  LIMF-REC-TYPE        PIC X(2).
           05  LIMF-LIMIT-NO              PIC X(12).
           05  LIMF-FLEET-REF             PIC X(16).
           05  LIMF-CARGO-CLASS           PIC X(4).
           05  LIMF-INSURED-NAME          PIC X(60).
           05  LIMF-TREATY-REF            PIC X(12).
           05  LIMF-SETTLEMENT-DATE       PIC 9(8).
           05  LIMF-SETTLEMENT-DATE-R REDEFINES LIMF-SETTLEMENT-DATE.
               10  LIMF-YYYY  PIC 9(4).
               10  LIMF-MM    PIC 99.
               10  LIMF-DD    PIC 99.
           05  LIMF-COUNTRY-CODE          PIC X(2).
           05  LIMF-QUANTITY              PIC S9(9) COMP.
           05  LIMF-VESSEL-NAME           PIC X(40).
           05  LIMF-PORT-OF-DISCHARGE     PIC X(5).
           05  LIMF-CANCELLED-FLAG        PIC X.
           05  LIMF-LIEN-FLAG             PIC X.
           05  LIMF-CURRENCY-CODE         PIC X(3).
           05  LIMF-FILLER          PIC X(18).
