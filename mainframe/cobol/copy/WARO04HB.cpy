      * ==================================================================
      * COPYBOOK : WARO04HB - LEVANT OFFSHORE WARRANTY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  WARO04HB.
           05  WARO-REC-TYPE        PIC X(2).
           05  WARO-WARRANTY-NO           PIC X(12).
           05  WARO-OFFSHORE-REF          PIC X(16).
           05  WARO-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  WARO-PERIL-CODE            PIC X(4).
           05  WARO-PORT-OF-LOADING       PIC X(5).
           05  WARO-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  WARO-EXPIRY-DATE           PIC 9(8).
           05  WARO-EXPIRY-DATE-R REDEFINES WARO-EXPIRY-DATE.
               10  WARO-YYYY  PIC 9(4).
               10  WARO-MM    PIC 99.
               10  WARO-DD    PIC 99.
           05  WARO-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  WARO-PORT-OF-DISCHARGE     PIC X(5).
           05  WARO-UPDATED-TS            PIC X(26).
           05  WARO-CONTAINER-COUNT       PIC S9(9) COMP.
           05  WARO-CURRENCY-CODE         PIC X(3).
           05  WARO-FILLER          PIC X(39).
