      * ==================================================================
      * COPYBOOK : RATI0774 - NORDIC1INLAND RATE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RATI0774.
           05  RATI-REC-TYPE        PIC X(2).
           05  RATI-RATE-NO               PIC X(12).
           05  RATI-INLAND-REF            PIC X(16).
           05  RATI-LINE-COUNT            PIC S9(9) COMP.
           05  RATI-REMARKS               PIC X(120).
           05  RATI-STATUS-CODE           PIC X(3).
           05  RATI-COUNTRY-CODE          PIC X(2).
           05  RATI-PORT-OF-LOADING       PIC X(5).
           05  RATI-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  RATI-PORT-OF-DISCHARGE     PIC X(5).
           05  RATI-CONTAINER-COUNT       PIC S9(9) COMP.
           05  RATI-VOYAGE-REF            PIC X(16).
           05  RATI-PERIL-CODE            PIC X(4).
           05  RATI-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  RATI-SETTLEMENT-DATE       PIC 9(8).
           05  RATI-SETTLEMENT-DATE-R REDEFINES RATI-SETTLEMENT-DATE.
               10  RATI-YYYY  PIC 9(4).
               10  RATI-MM    PIC 99.
               10  RATI-DD    PIC 99.
           05  RATI-FILLER          PIC X(32).
