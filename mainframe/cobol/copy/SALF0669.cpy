      * ==================================================================
      * COPYBOOK : SALF0669 - AMER1FLEET SALVAGE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SALF0669.
           05  SALF-REC-TYPE        PIC X(2).
           05  SALF-SALVAGE-NO            PIC X(12).
           05  SALF-FLEET-REF             PIC X(16).
           05  SALF-CURRENCY-CODE         PIC X(3).
           05  SALF-PORT-OF-LOADING       PIC X(5).
           05  SALF-SURVEYOR-REF          PIC X(12).
           05  SALF-EXPIRY-DATE           PIC 9(8).
           05  SALF-EXPIRY-DATE-R REDEFINES SALF-EXPIRY-DATE.
               10  SALF-YYYY  PIC 9(4).
               10  SALF-MM    PIC 99.
               10  SALF-DD    PIC 99.
           05  SALF-UPDATED-TS            PIC X(26).
           05  SALF-VESSEL-NAME           PIC X(40).
           05  SALF-LIEN-FLAG             PIC X.
           05  SALF-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  SALF-PERIL-CODE            PIC X(4).
           05  SALF-FILLER          PIC X(25).
