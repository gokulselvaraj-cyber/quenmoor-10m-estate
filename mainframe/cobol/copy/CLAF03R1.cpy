      * ==================================================================
      * COPYBOOK : CLAF03R1 - GULF FLEET CLAIM RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CLAF03R1.
           05  CLAF-REC-TYPE        PIC X(2).
           05  CLAF-CLAIM-NO              PIC X(12).
           05  CLAF-FLEET-REF             PIC X(16).
           05  CLAF-PRIORITY              PIC S9(9) COMP.
           05  CLAF-PORT-OF-DISCHARGE     PIC X(5).
           05  CLAF-COUNTRY-CODE          PIC X(2).
           05  CLAF-SETTLEMENT-DATE       PIC 9(8).
           05  CLAF-SETTLEMENT-DATE-R REDEFINES CLAF-SETTLEMENT-DATE.
               10  CLAF-YYYY  PIC 9(4).
               10  CLAF-MM    PIC 99.
               10  CLAF-DD    PIC 99.
           05  CLAF-STATUS-CODE           PIC X(3).
           05  CLAF-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  CLAF-EXPIRY-DATE           PIC 9(8).
           05  CLAF-EXPIRY-DATE-R REDEFINES CLAF-EXPIRY-DATE.
               10  CLAF-YYYY  PIC 9(4).
               10  CLAF-MM    PIC 99.
               10  CLAF-DD    PIC 99.
           05  CLAF-PORT-OF-LOADING       PIC X(5).
           05  CLAF-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CLAF-UPDATED-TS            PIC X(26).
           05  CLAF-VOYAGE-REF            PIC X(16).
           05  CLAF-FILLER          PIC X(29).
