      * ==================================================================
      * COPYBOOK : INSM03JA - GULF MARINE INSPECTION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INSM03JA.
           05  INSM-REC-TYPE        PIC X(2).
           05  INSM-INSPECTION-NO         PIC X(12).
           05  INSM-MARINE-REF            PIC X(12).
           05  INSM-COUNTRY-CODE          PIC X(2).
           05  INSM-PORT-OF-DISCHARGE     PIC X(5).
           05  INSM-SETTLEMENT-DATE       PIC 9(8).
           05  INSM-SETTLEMENT-DATE-R REDEFINES INSM-SETTLEMENT-DATE.
               10  INSM-YYYY  PIC 9(4).
               10  INSM-MM    PIC 99.
               10  INSM-DD    PIC 99.
           05  INSM-PERIL-CODE            PIC X(4).
           05  INSM-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  INSM-CANCELLED-FLAG        PIC X.
           05  INSM-PORT-OF-LOADING       PIC X(5).
           05  INSM-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  INSM-REMARKS               PIC X(120).
           05  INSM-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  INSM-FILLER          PIC X(38).
