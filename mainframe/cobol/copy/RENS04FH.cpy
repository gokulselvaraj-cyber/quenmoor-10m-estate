      * ==================================================================
      * COPYBOOK : RENS04FH - BALTIC STORAGE RENEWAL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RENS04FH.
           05  RENS-REC-TYPE        PIC X(2).
           05  RENS-RENEWAL-NO            PIC X(12).
           05  RENS-STORAGE-REF           PIC X(12).
           05  RENS-CREATED-TS            PIC X(26).
           05  RENS-CONTAINER-COUNT       PIC S9(9) COMP.
           05  RENS-CURRENCY-CODE         PIC X(3).
           05  RENS-CREATED-BY            PIC X(12).
           05  RENS-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  RENS-UPDATED-TS            PIC X(26).
           05  RENS-PORT-OF-DISCHARGE     PIC X(5).
           05  RENS-EXPIRY-DATE           PIC 9(8).
           05  RENS-EXPIRY-DATE-R REDEFINES RENS-EXPIRY-DATE.
               10  RENS-YYYY  PIC 9(4).
               10  RENS-MM    PIC 99.
               10  RENS-DD    PIC 99.
           05  RENS-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  RENS-FILLER          PIC X(21).
