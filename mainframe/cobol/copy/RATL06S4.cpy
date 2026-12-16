      * ==================================================================
      * COPYBOOK : RATL06S4 - NORDIC1LIABILITY RATE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RATL06S4.
           05  RATL-REC-TYPE        PIC X(2).
           05  RATL-RATE-NO               PIC X(12).
           05  RATL-LIABILITY-REF         PIC X(12).
           05  RATL-PORT-OF-LOADING       PIC X(5).
           05  RATL-STATUS-CODE           PIC X(3).
           05  RATL-UPDATED-TS            PIC X(26).
           05  RATL-SETTLEMENT-DATE       PIC 9(8).
           05  RATL-SETTLEMENT-DATE-R REDEFINES RATL-SETTLEMENT-DATE.
               10  RATL-YYYY  PIC 9(4).
               10  RATL-MM    PIC 99.
               10  RATL-DD    PIC 99.
           05  RATL-PRIORITY              PIC S9(9) COMP.
           05  RATL-CREATED-BY            PIC X(12).
           05  RATL-VOYAGE-REF            PIC X(16).
           05  RATL-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  RATL-INSURED-NAME          PIC X(60).
           05  RATL-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  RATL-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  RATL-PERIL-CODE            PIC X(4).
           05  RATL-FILLER          PIC X(20).
